#pragma once

#include <napi.h>
#include "IRSDKWrapper.h"

namespace NodeIrSdk
{
  Napi::Object telemetryValues(Napi::Env env, const Reader &reader, size_t index);
  Napi::Object telemetryDescription(Napi::Env env, const Reader &reader);
}
