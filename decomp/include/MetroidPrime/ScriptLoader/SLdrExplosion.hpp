#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrExplosionData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"

struct SLdrExplosion final : SGOComponentProperties {
  SLdrExplosionData mExplosionData;
  SLdrModelLightingData mModelLightingData;

  SLdrExplosion();
  SLdrExplosion(SLdrExplosion&& other) = default;
  ~SLdrExplosion() override;
  SLdrExplosion& operator=(SLdrExplosion&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrExplosion& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrExplosion& from, SLdrExplosion& to);
  static SLdrExplosion MakeCopy(const SLdrExplosion& from);
};
CHECK_SIZEOF(SLdrExplosion, 0x58);
