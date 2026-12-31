#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAmbientParticleEffectPrimitiveShapeProviderMP1 final : SGOComponentProperties {
  SLdrAmbientParticleEffectPrimitiveShapeProviderMP1();
  SLdrAmbientParticleEffectPrimitiveShapeProviderMP1(SLdrAmbientParticleEffectPrimitiveShapeProviderMP1&& other) = default;
  ~SLdrAmbientParticleEffectPrimitiveShapeProviderMP1() override;
  SLdrAmbientParticleEffectPrimitiveShapeProviderMP1& operator=(SLdrAmbientParticleEffectPrimitiveShapeProviderMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAmbientParticleEffectPrimitiveShapeProviderMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAmbientParticleEffectPrimitiveShapeProviderMP1& from, SLdrAmbientParticleEffectPrimitiveShapeProviderMP1& to);
  static SLdrAmbientParticleEffectPrimitiveShapeProviderMP1 MakeCopy(const SLdrAmbientParticleEffectPrimitiveShapeProviderMP1& from);
};
CHECK_SIZEOF(SLdrAmbientParticleEffectPrimitiveShapeProviderMP1, 0x8);
