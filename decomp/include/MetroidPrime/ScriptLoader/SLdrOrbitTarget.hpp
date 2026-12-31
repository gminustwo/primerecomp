#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOrbitLockOn.hpp"

struct SLdrOrbitTarget final : SGOComponentProperties {
  CVector3f x8_;
  rstl::rc_ptr< STypedefInterfaceProperties > x18_;
  SLdrOrbitLockOn mOrbitLockOn;
  CMayaSpline x78_;
  CMayaSpline xb0_;
  float xe8_;
  bool xec_;

  SLdrOrbitTarget();
  SLdrOrbitTarget(SLdrOrbitTarget&& other) = default;
  ~SLdrOrbitTarget() override;
  SLdrOrbitTarget& operator=(SLdrOrbitTarget&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrOrbitTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOrbitTarget& from, SLdrOrbitTarget& to);
  static SLdrOrbitTarget MakeCopy(const SLdrOrbitTarget& from);
};
CHECK_SIZEOF(SLdrOrbitTarget, 0xf0);
