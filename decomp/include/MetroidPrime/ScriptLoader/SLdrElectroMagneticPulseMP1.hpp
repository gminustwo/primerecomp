#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrElectroMagneticPulseMP1 final : SGOComponentProperties {
  CObjectId mParticleDesc;
  float mInitialRadius;
  float mFinalRadius;
  float mDuration;
  float mInterferenceDur;
  float x28_;
  float mInterferenceMag;
  float x30_;

  SLdrElectroMagneticPulseMP1();
  SLdrElectroMagneticPulseMP1(SLdrElectroMagneticPulseMP1&& other) = default;
  ~SLdrElectroMagneticPulseMP1() override;
  SLdrElectroMagneticPulseMP1& operator=(SLdrElectroMagneticPulseMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrElectroMagneticPulseMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrElectroMagneticPulseMP1& from, SLdrElectroMagneticPulseMP1& to);
  static SLdrElectroMagneticPulseMP1 MakeCopy(const SLdrElectroMagneticPulseMP1& from);
};
CHECK_SIZEOF(SLdrElectroMagneticPulseMP1, 0x38);
