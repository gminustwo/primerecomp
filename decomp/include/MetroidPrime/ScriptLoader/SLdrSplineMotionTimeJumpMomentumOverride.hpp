#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPlatformRiderJumpMomentumOverride.hpp"

class CSplineMotionTimeJumpMomentumOverride;

struct SLdrSplineMotionTimeJumpMomentumOverride final : SLdrIPlatformRiderJumpMomentumOverride {
  CMayaSpline mSpline;

  SLdrSplineMotionTimeJumpMomentumOverride();
  SLdrSplineMotionTimeJumpMomentumOverride(SLdrSplineMotionTimeJumpMomentumOverride&& other) = default;
  ~SLdrSplineMotionTimeJumpMomentumOverride() override;
  SLdrSplineMotionTimeJumpMomentumOverride& operator=(SLdrSplineMotionTimeJumpMomentumOverride&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPlatformRiderJumpMomentumOverride > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPlatformRiderJumpMomentumOverride >& self) const override;
  rstl::auto_ptr< CSplineMotionTimeJumpMomentumOverride > BuildTypedef(const rstl::rc_ptr< SLdrSplineMotionTimeJumpMomentumOverride >& self) const;

  static void Load(SLdrSplineMotionTimeJumpMomentumOverride& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSplineMotionTimeJumpMomentumOverride& from, SLdrSplineMotionTimeJumpMomentumOverride& to);
  static SLdrSplineMotionTimeJumpMomentumOverride MakeCopy(const SLdrSplineMotionTimeJumpMomentumOverride& from);
};
CHECK_SIZEOF(SLdrSplineMotionTimeJumpMomentumOverride, 0x40);
