#pragma once

#include <napi.h>
#include "IRSDKWrapper.h"

namespace NodeIrSdk
{
  Napi::Object telemetryValues(Napi::Env env, const Reader &reader);
  Napi::Object telemetryDescription(Napi::Env env, const Reader &reader);
}
