#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSoundVolumeModifier final : SGOComponentProperties {
  CMayaSpline mSpline;
  bool x40_;
  bool x41_;

  SLdrSoundVolumeModifier();
  SLdrSoundVolumeModifier(SLdrSoundVolumeModifier&& other) = default;
  ~SLdrSoundVolumeModifier() override;
  SLdrSoundVolumeModifier& operator=(SLdrSoundVolumeModifier&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSoundVolumeModifier& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSoundVolumeModifier& from, SLdrSoundVolumeModifier& to);
  static SLdrSoundVolumeModifier MakeCopy(const SLdrSoundVolumeModifier& from);
};
CHECK_SIZEOF(SLdrSoundVolumeModifier, 0x48);
