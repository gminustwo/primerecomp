#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRoomRenderSettings.hpp"

struct SLdrRoomSettings final : SGOComponentProperties {
  SLdrRoomRenderSettings mRoomRenderSettings;

  SLdrRoomSettings();
  SLdrRoomSettings(SLdrRoomSettings&& other) = default;
  ~SLdrRoomSettings() override;
  SLdrRoomSettings& operator=(SLdrRoomSettings&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRoomSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRoomSettings& from, SLdrRoomSettings& to);
  static SLdrRoomSettings MakeCopy(const SLdrRoomSettings& from);
};
CHECK_SIZEOF(SLdrRoomSettings, 0x10);
