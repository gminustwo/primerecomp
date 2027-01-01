#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionFlags.hpp"

struct SLdrCinematicCameraSettings final {
  SLdrFactionFlags mFactionFlags;
  float x68_;
  bool x6c_;
  bool x6d_;
  bool x6e_;
  bool x6f_;
  bool x70_;
  bool x71_;
  bool x72_;
  bool x73_;
  bool x74_;
  bool x75_;

  SLdrCinematicCameraSettings();
  SLdrCinematicCameraSettings(SLdrCinematicCameraSettings&& other) = default;
  ~SLdrCinematicCameraSettings();
  SLdrCinematicCameraSettings& operator=(SLdrCinematicCameraSettings&& other) = default;

  static void Load(SLdrCinematicCameraSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCinematicCameraSettings& from, SLdrCinematicCameraSettings& to);
  static SLdrCinematicCameraSettings MakeCopy(const SLdrCinematicCameraSettings& from);
};
CHECK_SIZEOF(SLdrCinematicCameraSettings, 0x78);
