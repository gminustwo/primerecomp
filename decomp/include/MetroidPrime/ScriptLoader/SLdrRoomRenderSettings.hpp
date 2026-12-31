#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRoomRenderSettings final {
  bool x0_;

  SLdrRoomRenderSettings();
  SLdrRoomRenderSettings(SLdrRoomRenderSettings&& other) = default;
  ~SLdrRoomRenderSettings();
  SLdrRoomRenderSettings& operator=(SLdrRoomRenderSettings&& other) = default;

  static void Load(SLdrRoomRenderSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRoomRenderSettings& from, SLdrRoomRenderSettings& to);
  static SLdrRoomRenderSettings MakeCopy(const SLdrRoomRenderSettings& from);
};
CHECK_SIZEOF(SLdrRoomRenderSettings, 0x1);
