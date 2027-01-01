#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCinematicCameraShot final : SGOComponentProperties {
  CDataEnumValue x8_;
  CDataEnumValue xc_;
  bool x10_;
  bool x11_;
  bool x12_;
  bool x13_;
  bool x14_;

  SLdrCinematicCameraShot();
  SLdrCinematicCameraShot(SLdrCinematicCameraShot&& other) = default;
  ~SLdrCinematicCameraShot() override;
  SLdrCinematicCameraShot& operator=(SLdrCinematicCameraShot&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCinematicCameraShot& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCinematicCameraShot& from, SLdrCinematicCameraShot& to);
  static SLdrCinematicCameraShot MakeCopy(const SLdrCinematicCameraShot& from);
};
CHECK_SIZEOF(SLdrCinematicCameraShot, 0x18);
