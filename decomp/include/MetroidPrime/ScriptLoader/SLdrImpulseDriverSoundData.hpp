#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrImpulseDriverSoundData final {
  uint x0_;
  float x4_;

  SLdrImpulseDriverSoundData();
  SLdrImpulseDriverSoundData(SLdrImpulseDriverSoundData&& other) = default;
  ~SLdrImpulseDriverSoundData();
  SLdrImpulseDriverSoundData& operator=(SLdrImpulseDriverSoundData&& other) = default;

  static void Load(SLdrImpulseDriverSoundData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrImpulseDriverSoundData& from, SLdrImpulseDriverSoundData& to);
  static SLdrImpulseDriverSoundData MakeCopy(const SLdrImpulseDriverSoundData& from);
};
CHECK_SIZEOF(SLdrImpulseDriverSoundData, 0x8);
