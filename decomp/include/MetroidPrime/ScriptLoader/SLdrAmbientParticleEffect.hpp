#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

struct SLdrAmbientParticleEffect final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x8_;
  rstl::rc_ptr< STypedefInterfaceProperties > x30_;
  TSLdrVector< int > x40_;
  CMayaSpline x68_;
  CMayaSpline xa0_;
  float xd8_;
  float xdc_;
  float xe0_;
  bool xe4_;

  SLdrAmbientParticleEffect();
  SLdrAmbientParticleEffect(SLdrAmbientParticleEffect&& other) = default;
  ~SLdrAmbientParticleEffect() override;
  SLdrAmbientParticleEffect& operator=(SLdrAmbientParticleEffect&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAmbientParticleEffect& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAmbientParticleEffect& from, SLdrAmbientParticleEffect& to);
  static SLdrAmbientParticleEffect MakeCopy(const SLdrAmbientParticleEffect& from);
};
CHECK_SIZEOF(SLdrAmbientParticleEffect, 0xe8);
