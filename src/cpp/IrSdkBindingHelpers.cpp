#include "IrSdkBindingHelpers.h"
#include <string_view>

namespace NodeIrSdk
{
  struct MaskName
  {
    int val;
    const char *name;
  };

  constexpr MaskName FLAG_MASKS[] = {
      {static_cast<int>(irsdk_checkered), "Checkered"},
      {static_cast<int>(irsdk_white), "White"},
      {static_cast<int>(irsdk_green), "Green"},
      {static_cast<int>(irsdk_yellow), "Yellow"},
      {static_cast<int>(irsdk_red), "Red"},
      {static_cast<int>(irsdk_blue), "Blue"},
      {static_cast<int>(irsdk_debris), "Debris"},
      {static_cast<int>(irsdk_crossed), "Crossed"},
      {static_cast<int>(irsdk_yellowWaving), "YellowWaving"},
      {static_cast<int>(irsdk_oneLapToGreen), "OneLapToGreen"},
      {static_cast<int>(irsdk_greenHeld), "GreenHeld"},
      {static_cast<int>(irsdk_tenToGo), "TenToGo"},
      {static_cast<int>(irsdk_fiveToGo), "FiveToGo"},
      {static_cast<int>(irsdk_randomWaving), "RandomWaving"},
      {static_cast<int>(irsdk_caution), "Caution"},
      {static_cast<int>(irsdk_cautionWaving), "CautionWaving"},

      // drivers black flags
      {static_cast<int>(irsdk_black), "Black"},
      {static_cast<int>(irsdk_disqualify), "Disqualify"},
      {static_cast<int>(irsdk_servicible), "Servicible"},
      {static_cast<int>(irsdk_furled), "Furled"},
      {static_cast<int>(irsdk_repair), "Repair"},
      {static_cast<int>(irsdk_dqScoringInvalid), "DQScoringInvalid"},

      // start lights
      {static_cast<int>(irsdk_startHidden), "StartHidden"},
      {static_cast<int>(irsdk_startReady), "StartReady"},
      {static_cast<int>(irsdk_startSet), "StartSet"},
      {static_cast<int>(irsdk_startGo), "StartGo"}};

  constexpr MaskName PIT_SV_MASKS[] = {
      {static_cast<int>(irsdk_LFTireChange), "LFTireChange"},
      {static_cast<int>(irsdk_RFTireChange), "RFTireChange"},
      {static_cast<int>(irsdk_LRTireChange), "LRTireChange"},
      {static_cast<int>(irsdk_RRTireChange), "RRTireChange"},

      {static_cast<int>(irsdk_FuelFill), "FuelFill"},
      {static_cast<int>(irsdk_WindshieldTearoff), "WindshieldTearoff"},
      {static_cast<int>(irsdk_FastRepair), "FastRepair"}};

  constexpr MaskName PIT_SV_STATUS[] = {
      {static_cast<int>(irsdk_PitSvNone), "PitSvNone"},
      {static_cast<int>(irsdk_PitSvInProgress), "PitSvInProgress"},
      {static_cast<int>(irsdk_PitSvComplete), "PitSvComplete"},
      {static_cast<int>(irsdk_PitSvTooFarLeft), "PitSvTooFarLeft"},
      {static_cast<int>(irsdk_PitSvTooFarRight), "PitSvTooFarRight"},
      {static_cast<int>(irsdk_PitSvTooFarForward), "PitSvTooFarForward"},
      {static_cast<int>(irsdk_PitSvTooFarBack), "PitSvTooFarBack"},
      {static_cast<int>(irsdk_PitSvBadAngle), "PitSvBadAngle"},
      {static_cast<int>(irsdk_PitSvCantFixThat), "PitSvCantFixThat"},
  };

  constexpr MaskName CAMERA_STATE_MASKS[] = {
      {static_cast<int>(irsdk_IsSessionScreen), "IsSessionScreen"},
      {static_cast<int>(irsdk_IsScenicActive), "IsScenicActive"},

      // these can be changed with a broadcast message
      {static_cast<int>(irsdk_CamToolActive), "CamToolActive"},
      {static_cast<int>(irsdk_UIHidden), "UIHidden"},
      {static_cast<int>(irsdk_UseAutoShotSelection), "UseAutoShotSelection"},
      {static_cast<int>(irsdk_UseTemporaryEdits), "UseTemporaryEdits"},
      {static_cast<int>(irsdk_UseKeyAcceleration), "UseKeyAcceleration"},
      {static_cast<int>(irsdk_UseKey10xAcceleration), "UseKey10xAcceleration"},
      {static_cast<int>(irsdk_UseMouseAimMode), "UseMouseAimMode"}};

  constexpr MaskName ENGINE_WARNINGS_MASKS[] = {
      {static_cast<int>(irsdk_waterTempWarning), "WaterTempWarning"},
      {static_cast<int>(irsdk_fuelPressureWarning), "FuelPressureWarning"},
      {static_cast<int>(irsdk_oilPressureWarning), "OilPressureWarning"},
      {static_cast<int>(irsdk_engineStalled), "EngineStalled"},
      {static_cast<int>(irsdk_pitSpeedLimiter), "PitSpeedLimiter"},
      {static_cast<int>(irsdk_revLimiterActive), "RevLimiterActive"},
      {static_cast<int>(irsdk_oilTempWarning), "OilTempWarning"},
      {static_cast<int>(irsdk_mandRepNeeded), "MandatoryRepairNeeded"},
      {static_cast<int>(irsdk_optRepNeeded), "OptionalRepairNeeded"}};

  constexpr MaskName SESSION_STATES[] = {
      {static_cast<int>(irsdk_StateInvalid), "Invalid"},
      {static_cast<int>(irsdk_StateGetInCar), "GetInCar"},
      {static_cast<int>(irsdk_StateWarmup), "Warmup"},
      {static_cast<int>(irsdk_StateParadeLaps), "ParadeLaps"},
      {static_cast<int>(irsdk_StateRacing), "Racing"},
      {static_cast<int>(irsdk_StateCheckered), "Checkered"},
      {static_cast<int>(irsdk_StateCoolDown), "CoolDown"}};

  constexpr MaskName TRACK_LOCS[] = {
      {static_cast<int>(irsdk_NotInWorld), "NotInWorld"},
      {static_cast<int>(irsdk_OffTrack), "OffTrack"},
      {static_cast<int>(irsdk_InPitStall), "InPitStall"},
      {static_cast<int>(irsdk_AproachingPits), "AproachingPits"},
      {static_cast<int>(irsdk_OnTrack), "OnTrack"}};

  constexpr MaskName TRACK_SURF[] = {
      {static_cast<int>(irsdk_SurfaceNotInWorld), "SurfaceNotInWorld"},
      {static_cast<int>(irsdk_UndefinedMaterial), "UndefinedMaterial"},

      {static_cast<int>(irsdk_Asphalt1Material), "Asphalt1Material"},
      {static_cast<int>(irsdk_Asphalt2Material), "Asphalt2Material"},
      {static_cast<int>(irsdk_Asphalt3Material), "Asphalt3Material"},
      {static_cast<int>(irsdk_Asphalt4Material), "Asphalt4Material"},
      {static_cast<int>(irsdk_Concrete1Material), "Concrete1Material"},
      {static_cast<int>(irsdk_Concrete2Material), "Concrete2Material"},
      {static_cast<int>(irsdk_RacingDirt1Material), "RacingDirt1Material"},
      {static_cast<int>(irsdk_RacingDirt2Material), "RacingDirt2Material"},
      {static_cast<int>(irsdk_Paint1Material), "Paint1Material"},
      {static_cast<int>(irsdk_Paint2Material), "Paint2Material"},
      {static_cast<int>(irsdk_Rumble1Material), "Rumble1Material"},
      {static_cast<int>(irsdk_Rumble2Material), "Rumble2Material"},
      {static_cast<int>(irsdk_Rumble3Material), "Rumble3Material"},
      {static_cast<int>(irsdk_Rumble4Material), "Rumble4Material"},

      {static_cast<int>(irsdk_Grass1Material), "Grass1Material"},
      {static_cast<int>(irsdk_Grass2Material), "Grass2Material"},
      {static_cast<int>(irsdk_Grass3Material), "Grass3Material"},
      {static_cast<int>(irsdk_Grass4Material), "Grass4Material"},
      {static_cast<int>(irsdk_Dirt1Material), "Dirt1Material"},
      {static_cast<int>(irsdk_Dirt2Material), "Dirt2Material"},
      {static_cast<int>(irsdk_Dirt3Material), "Dirt3Material"},
      {static_cast<int>(irsdk_Dirt4Material), "Dirt4Material"},
      {static_cast<int>(irsdk_SandMaterial), "SandMaterial"},
      {static_cast<int>(irsdk_Gravel1Material), "Gravel1Material"},
      {static_cast<int>(irsdk_Gravel2Material), "Gravel2Material"},
      {static_cast<int>(irsdk_GrasscreteMaterial), "GrasscreteMaterial"},
      {static_cast<int>(irsdk_AstroturfMaterial), "AstroturfMaterial"},
  };

  constexpr MaskName CAR_BESIDE[] = {
      {static_cast<int>(irsdk_LROff), "LROff"},
      {static_cast<int>(irsdk_LRClear), "LRClear"},               // no cars around us.
      {static_cast<int>(irsdk_LRCarLeft), "LRCarLeft"},           // there is a car to our left.
      {static_cast<int>(irsdk_LRCarRight), "LRCarRight"},         // there is a car to our right.
      {static_cast<int>(irsdk_LRCarLeftRight), "LRCarLeftRight"}, // there are cars on each side.
      {static_cast<int>(irsdk_LR2CarsLeft), "LR2CarsLeft"},       // there are two cars to our left.
      {static_cast<int>(irsdk_LR2CarsRight), "LR2CarsRight"}      // there are two cars to our right.
  };

  constexpr MaskName PACE_MODE[] = {
      {static_cast<int>(irsdk_PaceModeSingleFileStart), "PaceModeSingleFile"},
      {static_cast<int>(irsdk_PaceModeDoubleFileStart), "PaceModeDoubleFile"},
      {static_cast<int>(irsdk_PaceModeSingleFileRestart), "PaceModeSingleFileRestart"},
      {static_cast<int>(irsdk_PaceModeDoubleFileRestart), "PaceModeDoubleFileRestart"},
      {static_cast<int>(irsdk_PaceModeNotPacing), "PaceModeNotPacing"},
  };

  constexpr MaskName PACE_FLAGS[] = {
      {static_cast<int>(irsdk_PaceFlagsEndOfLine), "PaceFlagsEndOfLine"},
      {static_cast<int>(irsdk_PaceFlagsFreePass), "PaceFlagsFreePass"},
      {irsdk_PaceFlagsWavedAround, "PaceFlagsWavedAround"},
  };

  constexpr MaskName TRACK_WETNESS[] = {
      {static_cast<int>(irsdk_TrackWetness_UNKNOWN), "Unknown"},
      {static_cast<int>(irsdk_TrackWetness_Dry), "Dry"},
      {static_cast<int>(irsdk_TrackWetness_MostlyDry), "MostlyDry"},
      {static_cast<int>(irsdk_TrackWetness_VeryLightlyWet), "VeryLightlyWet"},
      {static_cast<int>(irsdk_TrackWetness_LightlyWet), "LightlyWet"},
      {static_cast<int>(irsdk_TrackWetness_ModeratelyWet), "ModeratelyWet"},
      {static_cast<int>(irsdk_TrackWetness_VeryWet), "VeryWet"},
      {static_cast<int>(irsdk_TrackWetness_ExtremelyWet), "ExtremelyWet"},
  };

  // Telemetry rows are packed, so even doubles can be unaligned.
  template <typename T>
  static T readValue(const char *data)
  {
    T value;
    std::memcpy(&value, data, sizeof(value));
    return value;
  }

  template <size_t N>
  static Napi::Value enumValue(Napi::Env env, int value, const MaskName (&names)[N])
  {
    for (const auto &entry : names)
      if (entry.val == value)
        return Napi::String::New(env, entry.name);
    return Napi::Number::New(env, value);
  }

  template <size_t N>
  static Napi::Array flags(Napi::Env env, int value, const MaskName (&names)[N])
  {
    auto result = Napi::Array::New(env);
    uint32_t index = 0;
    for (const auto &entry : names)
      if ((value & entry.val) == entry.val)
        result.Set(index++, entry.name);
    return result;
  }

  static Napi::Value incident(Napi::Env env, int value)
  {
    // Older builds can send just the report byte. When present, the
    // independent penalty byte takes precedence over its default points.
    static constexpr const char *reports[] = {
      "NoPenalty", "OutOfControl", "OffTrack", "OffTrackOngoing", "Contact",
      "Contact", "Contact", "CarContact", "CarContact"
    };
    static constexpr int defaults[] = {0, 2, 1, 0, 0, 2, 0, 0, 4};
    static constexpr int points[] = {0, 0, 1, 2, 4};
    const int report = value & IRSDK_INCIDENT_REP_MASK;
    const int penalty = (value & IRSDK_INCIDENT_PEN_MASK) >> 8;
    if (report > irsdk_Incident_RepCollisionWithCar || penalty > 4)
      return Napi::Number::New(env, value);

    const int count = penalty ? points[penalty] : defaults[report];
    return Napi::String::New(env, std::string(reports[report]) + "(" + std::to_string(count) + "x)");
  }

  static Napi::Value convert(Napi::Env env, int type, std::string_view unit, const char *data)
  {
    switch (type)
    {
    case irsdk_char:
    {
      const char16_t character = static_cast<unsigned char>(*data);
      return Napi::String::New(env, &character, 1);
    }
    case irsdk_bool:
      return Napi::Boolean::New(env, *data != 0);
    case irsdk_float:
      return Napi::Number::New(env, readValue<float>(data));
    case irsdk_double:
      return Napi::Number::New(env, readValue<double>(data));
    case irsdk_int:
    {
      const auto value = readValue<int>(data);
      if (unit == "irsdk_SessionState") return enumValue(env, value, SESSION_STATES);
      if (unit == "irsdk_TrkLoc") return enumValue(env, value, TRACK_LOCS);
      if (unit == "irsdk_TrkSurf") return enumValue(env, value, TRACK_SURF);
      if (unit == "irsdk_PitSvStatus") return enumValue(env, value, PIT_SV_STATUS);
      if (unit == "irsdk_PaceMode") return enumValue(env, value, PACE_MODE);
      if (unit == "irsdk_CarLeftRight") return enumValue(env, value, CAR_BESIDE);
      if (unit == "irsdk_TrackWetness") return enumValue(env, value, TRACK_WETNESS);
      if (unit == "irsdk_IncidentFlags") return incident(env, value);
      return Napi::Number::New(env, value);
    }
    case irsdk_bitField:
    {
      const auto value = readValue<int>(data);
      if (unit == "irsdk_Flags") return flags(env, value, FLAG_MASKS);
      if (unit == "irsdk_CameraState") return flags(env, value, CAMERA_STATE_MASKS);
      if (unit == "irsdk_EngineWarnings") return flags(env, value, ENGINE_WARNINGS_MASKS);
      if (unit == "irsdk_PitSvFlags") return flags(env, value, PIT_SV_MASKS);
      if (unit == "irsdk_PaceFlags") return flags(env, value, PACE_FLAGS);
      return Napi::Number::New(env, value);
    }
    default:
      return env.Undefined();
    }
  }

  Napi::Object telemetryValues(Napi::Env env, const Reader &reader, size_t index)
  {
    if (index >= reader.frameCount())
      throw Napi::RangeError::New(env, "Invalid telemetry frame index");
    auto values = Napi::Object::New(env);
    for (const auto &v : reader.headers())
    {
      const char *start = reader.data(index) + v.offset;
      const std::string_view unit(v.unit);
      if (v.count == 1)
        values.Set(v.name, convert(env, v.type, unit, start));
      else
      {
        auto items = Napi::Array::New(env, v.count);
        for (int i = 0; i < v.count; ++i)
          items.Set(i, convert(env, v.type, unit, start + i * irsdk_VarTypeBytes[v.type]));
        values.Set(v.name, items);
      }
    }
    return values;
  }

  Napi::Object telemetryDescription(Napi::Env env, const Reader &reader)
  {
    static constexpr const char *types[] = {"char", "bool", "int", "bitField", "float", "double"};
    auto result = Napi::Object::New(env);
    for (const auto &v : reader.headers())
    {
      auto item = Napi::Object::New(env);
      item.Set("name", v.name);
      item.Set("desc", v.desc);
      item.Set("unit", v.unit);
      item.Set("count", v.count);
      item.Set("type", types[v.type]);
      result.Set(v.name, item);
    }
    return result;
  }
}
