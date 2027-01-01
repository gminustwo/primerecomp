#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCausticVolumeAttenuation.hpp"
#include "MetroidPrime/ScriptLoader/SLdrWaterDirection.hpp"

struct SLdrCausticVolume final : SGOComponentProperties {
  CColor4f x8_;
  CObjectId x18_;
  SLdrCausticVolumeAttenuation mCausticVolumeAttenuation;
  SLdrWaterDirection mWaterDirection;
  CVector3f x48_;
  uint x54_;
  uint x58_;

  SLdrCausticVolume();
  SLdrCausticVolume(SLdrCausticVolume&& other) = default;
  ~SLdrCausticVolume() override;
  SLdrCausticVolume& operator=(SLdrCausticVolume&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCausticVolume& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCausticVolume& from, SLdrCausticVolume& to);
  static SLdrCausticVolume MakeCopy(const SLdrCausticVolume& from);
};
CHECK_SIZEOF(SLdrCausticVolume, 0x60);
