#include "IRSDKWrapper.h"
#include <atomic>
#include <cstddef>
#include <utility>

namespace NodeIrSdk
{
  static_assert(sizeof(irsdk_header) == 112);
  static_assert(offsetof(irsdk_header, curBufTickCount) == 40);
  static_assert(offsetof(irsdk_header, curBuf) == 44);
  static_assert(offsetof(irsdk_header, varBuf) == 48);
  static_assert(sizeof(irsdk_varBuf) == 16);
  static_assert(offsetof(irsdk_varBuf, tickCountBegin) == 8);
  static_assert(sizeof(irsdk_varHeader) == 144);

  bool IRSDKWrapper::startup()
  {
    if (isInitialized())
      return true;

    if (!sharedMem.open(IRSDK_MEMMAPFILENAME) || sharedMem.size() < sizeof(irsdk_header) ||
        !dataEvent.create(IRSDK_DATAVALIDEVENTNAME))
    {
      shutdown();
      return false;
    }
    return true;
  }

  void IRSDKWrapper::shutdown()
  {
    sharedMem.close();
    dataEvent.close();
    reader = Reader{};
  }

  bool MemoryView::contains(int offset, size_t length) const
  {
    return bytes && offset >= 0 && static_cast<size_t>(offset) <= size && length <= size - offset;
  }

  // A view can start at an unaligned byte offset in a Node Buffer.
  static irsdk_header readHeader(MemoryView view)
  {
    irsdk_header header;
    std::memcpy(&header, view.bytes, sizeof(header));
    return header;
  }

  bool MemoryView::connected() const
  {
    return contains(0, sizeof(irsdk_header)) && (readHeader(*this).status & irsdk_stConnected);
  }

  bool Reader::updateSessionInfo(MemoryView view)
  {
    if (!view.connected())
      return false;

    const auto h = readHeader(view);
    if (lastSessionUpdate == h.sessionInfoUpdate || h.sessionInfoLen <= 0 ||
        !view.contains(h.sessionInfoOffset, h.sessionInfoLen))
      return false;

    std::string next(view.bytes + h.sessionInfoOffset, h.sessionInfoLen);
    std::atomic_thread_fence(std::memory_order_acq_rel);
    if (readHeader(view).sessionInfoUpdate != h.sessionInfoUpdate)
      return false;

    const auto end = next.find('\0');
    if (end != std::string::npos)
      next.resize(end);
    if (next.empty())
      return false;

    session = std::move(next);
    lastSessionUpdate = h.sessionInfoUpdate;
    return true;
  }

  bool Reader::readHeaders(MemoryView view, const irsdk_header &h)
  {
    if (h.numVars <= 0 || static_cast<size_t>(h.numVars) > view.size / sizeof(irsdk_varHeader) ||
        !view.contains(h.varHeaderOffset, h.numVars * sizeof(irsdk_varHeader)))
      return false;

    // Copy once per layout. Never follow offsets from mutable shared metadata
    // after validating them, even if the sim is switching sessions.
    std::vector<irsdk_varHeader> next(h.numVars);
    std::memcpy(next.data(), view.bytes + h.varHeaderOffset, next.size() * sizeof(irsdk_varHeader));
    for (auto &v : next)
    {
      if (v.type < 0 || v.type >= irsdk_ETCount || v.offset < 0 || v.offset >= h.bufLen ||
          v.count <= 0 || v.count > (h.bufLen - v.offset) / irsdk_VarTypeBytes[v.type])
        return false;

      v.name[sizeof(v.name) - 1] = '\0';
      v.desc[sizeof(v.desc) - 1] = '\0';
      v.unit[sizeof(v.unit) - 1] = '\0';
    }

    variables = std::move(next);
    headerOffset = h.varHeaderOffset;
    return true;
  }

  static bool copyRow(MemoryView view, const irsdk_header &h, int index, std::vector<char> &row)
  {
    const auto &buf = h.varBuf[index];
    if (!view.contains(buf.bufOffset, h.bufLen))
      return false;

    row.resize(h.bufLen);
    std::atomic_thread_fence(std::memory_order_acq_rel);
    std::memcpy(row.data(), view.bytes + buf.bufOffset, row.size());
    std::atomic_thread_fence(std::memory_order_acq_rel);
    // The completed tick stays unchanged while the producer overwrites
    // this row. The begin marker changes before the first byte is written.
    const auto after = readHeader(view);
    const auto &check = after.varBuf[index];
    return (after.status & irsdk_stConnected) && check.tickCount == buf.tickCount &&
           check.tickCountBegin == buf.tickCountBegin;
  }

  bool Reader::updateTelemetry(MemoryView view, bool recover)
  {
    count = 0;
    if (!view.contains(0, sizeof(irsdk_header)))
      return false;

    for (int attempt = 0; attempt < 2; ++attempt)
    {
      const auto h = readHeader(view);
      if (!(h.status & irsdk_stConnected) || h.numBuf <= 0 || h.numBuf > IRSDK_MAX_BUFS ||
          h.curBuf >= h.numBuf || h.bufLen <= 0)
        return false;

      // SDK 1.20 reused zero padding without changing IRSDK_VER. Older
      // mappings and disk recordings still need the highest completed tick.
      int latest = h.curBuf;
      bool legacy = h.curBufTickCount == 0 && h.curBuf == 0;
      for (int i = 0; legacy && i < h.numBuf; ++i)
        legacy = h.varBuf[i].tickCountBegin == 0;
      if (legacy)
      {
        for (int i = 1; i < h.numBuf; ++i)
          if (h.varBuf[i].tickCount > h.varBuf[latest].tickCount)
            latest = i;
      }

      const auto &buf = h.varBuf[latest];
      if (!legacy && (h.curBufTickCount != buf.tickCount || buf.tickCountBegin != buf.tickCount))
        continue;
      if (buf.tickCount == -1 || lastTick == buf.tickCount || !view.contains(buf.bufOffset, h.bufLen))
        return false;

      const bool changed = variables.size() != static_cast<size_t>(h.numVars) ||
                           headerOffset != h.varHeaderOffset ||
                           rows.front().size() != static_cast<size_t>(h.bufLen) ||
                           (lastTick && buf.tickCount < *lastTick);
      if (changed && !readHeaders(view, h))
        return false;

      // A Windows timer can wake after two publications. Copy retained rows
      // oldest first, bounded by the ring and the published tick. Never
      // follow a future tick or a slot the producer is already reusing.
      size_t copied = 0;
      if (recover && !legacy && !changed && lastTick && buf.tickCount > *lastTick + 1LL)
      {
        for (int age = h.numBuf - 1; age > 0; --age)
        {
          const auto tick = static_cast<long long>(buf.tickCount) - age;
          if (tick <= *lastTick)
            continue;
          const int index = (latest + h.numBuf - age) % h.numBuf;
          const auto &prior = h.varBuf[index];
          if (prior.tickCount == tick && prior.tickCountBegin == tick &&
              copyRow(view, h, index, rows.at(copied)))
            ++copied;
        }
      }
      if (copyRow(view, h, latest, rows.at(copied)))
      {
        count = copied + 1;
        lastTick = buf.tickCount;
        return true;
      }
    }
    return false;
  }
}
