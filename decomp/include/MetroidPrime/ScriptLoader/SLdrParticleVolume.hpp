#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"

struct SLdrParticleVolume final : SGOComponentProperties {
  CObjectId x8_;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x18_;
  CVector3f x40_;
  SLdrModelLightingData mModelLightingData;
  uint x64_;
  uint x68_;
  float x6c_;
  float x70_;
  uint x74_;
  bool x78_;
  bool x79_;

  SLdrParticleVolume();
  SLdrParticleVolume(SLdrParticleVolume&& other) = default;
  ~SLdrParticleVolume() override;
  SLdrParticleVolume& operator=(SLdrParticleVolume&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrParticleVolume& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrParticleVolume& from, SLdrParticleVolume& to);
  static SLdrParticleVolume MakeCopy(const SLdrParticleVolume& from);
};
CHECK_SIZEOF(SLdrParticleVolume, 0x80);
