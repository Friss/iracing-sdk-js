#include "IrSdkBindingHelpers.h"
#include "IrSdkCommand.h"
#include <cmath>
#include <limits>

namespace NodeIrSdk
{
  using namespace Napi;

  static Buffer<char> sessionBytes(Env env, const Reader &reader)
  {
    const auto &text = reader.sessionInfo();
    return Buffer<char>::Copy(env, text.data(), text.size());
  }

  static void sendCmd(const CallbackInfo &info)
  {
    if (!info.Env().GetInstanceData<IRSDKWrapper>()->view().connected())
      return;

    int args[4] = {};
    if (!info.Length() || info.Length() > 4)
      throw TypeError::New(info.Env(), "Expected 1 to 4 command arguments");

    for (size_t i = 0; i < info.Length(); ++i)
    {
      if (!info[i].IsNumber())
        throw TypeError::New(info.Env(), "Expected an int32 command argument");
      const double value = info[i].As<Number>().DoubleValue();
      if (std::trunc(value) != value || value < std::numeric_limits<int>::lowest() ||
          value > (std::numeric_limits<int>::max)())
        throw RangeError::New(info.Env(), "Expected an int32 command argument");
      args[i] = static_cast<int>(value);
    }

    if (info.Length() == 4)
      broadcastCmd(args[0], args[1], args[2], args[3]);
    else
      broadcastCmd(args[0], args[1], args[2]);
  }

  // An optional preceding snapshot simulates two polls of the same mapping.
  static Object readSnapshot(const CallbackInfo &info)
  {
    const auto env = info.Env();
    if (!info[0].IsBuffer())
      throw TypeError::New(env, "Expected a telemetry buffer");
    const auto bytes = info[0].As<Buffer<char>>();
    const MemoryView view{bytes.Data(), bytes.Length()};
    Reader reader;
    if (info[1].IsBuffer())
    {
      const auto prev = info[1].As<Buffer<char>>();
      if (!reader.updateTelemetry({prev.Data(), prev.Length()}))
        throw RangeError::New(env, "Invalid preceding iRacing snapshot");
    }
    if (!reader.updateTelemetry(view, true) || !reader.updateSessionInfo(view))
      throw RangeError::New(env, "Invalid or incomplete iRacing snapshot");

    auto result = Object::New(env);
    result.Set("values", telemetryValues(env, reader, reader.frameCount() - 1));
    if (info[1].IsBuffer())
    {
      auto recovered = Array::New(env);
      for (uint32_t i = 0; i + 1 < reader.frameCount(); ++i)
        recovered.Set(i, telemetryValues(env, reader, i));
      result.Set("recovered", recovered);
    }
    result.Set("description", telemetryDescription(env, reader));
    result.Set("sessionInfo", sessionBytes(env, reader));
    return result;
  }

  static Object init(Env env, Object exports)
  {
    // Each worker owns its mapping, row and session counters.
    auto *sdk = new IRSDKWrapper();
    env.SetInstanceData(sdk);
    exports.Set("start", Function::New(env, [sdk](const CallbackInfo &info) {
      return Boolean::New(info.Env(), sdk->startup());
    }));
    exports.Set("shutdown", Function::New(env, [sdk](const CallbackInfo &) {
      sdk->shutdown();
    }));
    exports.Set("isInitialized", Function::New(env, [sdk](const CallbackInfo &info) {
      return Boolean::New(info.Env(), sdk->isInitialized());
    }));
    exports.Set("isConnected", Function::New(env, [sdk](const CallbackInfo &info) {
      return Boolean::New(info.Env(), sdk->view().connected());
    }));
    exports.Set("updateSessionInfo", Function::New(env, [sdk](const CallbackInfo &info) {
      return Boolean::New(info.Env(), sdk->reader.updateSessionInfo(sdk->view()));
    }));
    exports.Set("getSessionInfo", Function::New(env, [sdk](const CallbackInfo &info) {
      return sessionBytes(info.Env(), sdk->reader);
    }));
    exports.Set("updateTelemetry", Function::New(env, [sdk](const CallbackInfo &info) {
      sdk->reader.updateTelemetry(sdk->view(), info[0].ToBoolean().Value());
      return Number::New(info.Env(), static_cast<double>(sdk->reader.frameCount()));
    }));
    exports.Set("getTelemetry", Function::New(env, [sdk](const CallbackInfo &info) {
      return telemetryValues(info.Env(), sdk->reader, info[0].ToNumber().Uint32Value());
    }));
    exports.Set("getTelemetryDescription", Function::New(env, [sdk](const CallbackInfo &info) {
      return telemetryDescription(info.Env(), sdk->reader);
    }));
    exports.Set("sendCmd", Function::New(env, sendCmd));
    exports.Set("readSnapshot", Function::New(env, readSnapshot));
    return exports;
  }

  NODE_API_MODULE(IrSdkNodeBindings, init)
}
