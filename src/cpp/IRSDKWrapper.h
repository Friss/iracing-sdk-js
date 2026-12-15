#pragma once

#include "irsdk/irsdk_defines.h"
#include "platform/platform.h"
#include <optional>
#include <string>
#include <vector>

namespace NodeIrSdk
{
  // Both the live mapping and recorded telemetry use offsets from byte zero.
  struct MemoryView
  {
    const char *bytes;
    size_t size;

    bool contains(int offset, size_t length) const;
    bool connected() const;
  };

  class Reader
  {
  public:
    bool updateTelemetry(MemoryView view);
    bool updateSessionInfo(MemoryView view);

    const std::string &sessionInfo() const { return session; }
    const std::vector<irsdk_varHeader> &headers() const { return variables; }
    const char *data() const { return row.data(); }

  private:
    bool readHeaders(MemoryView view, const irsdk_header &header);
    std::optional<int> lastTick;
    std::optional<int> lastSessionUpdate;
    int headerOffset = 0;
    std::vector<irsdk_varHeader> variables;
    std::vector<char> row;
    std::string session;
  };

  class IRSDKWrapper
  {
  public:
    bool startup();
    void shutdown();
    bool isInitialized() const { return sharedMem.isOpen(); }
    MemoryView view() const
    {
      return {static_cast<const char *>(sharedMem.getData()), sharedMem.size()};
    }
    Reader reader;

  private:
    platform::SharedMemory sharedMem;
    platform::Event dataEvent;
  };
}
