#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPlatformRiderJumpMomentumOverride.hpp"

class CPendulumJumpMomentumOverride;

struct SLdrPendulumJumpMomentumOverride final : SLdrIPlatformRiderJumpMomentumOverride {
  CMayaSpline mRightSpline;
  CMayaSpline mLeftSpline;

  SLdrPendulumJumpMomentumOverride();
  SLdrPendulumJumpMomentumOverride(SLdrPendulumJumpMomentumOverride&& other) = default;
  ~SLdrPendulumJumpMomentumOverride() override;
  SLdrPendulumJumpMomentumOverride& operator=(SLdrPendulumJumpMomentumOverride&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPlatformRiderJumpMomentumOverride > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPlatformRiderJumpMomentumOverride >& self) const override;
  rstl::auto_ptr< CPendulumJumpMomentumOverride > BuildTypedef(const rstl::rc_ptr< SLdrPendulumJumpMomentumOverride >& self) const;

  static void Load(SLdrPendulumJumpMomentumOverride& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPendulumJumpMomentumOverride& from, SLdrPendulumJumpMomentumOverride& to);
  static SLdrPendulumJumpMomentumOverride MakeCopy(const SLdrPendulumJumpMomentumOverride& from);
};
CHECK_SIZEOF(SLdrPendulumJumpMomentumOverride, 0x78);
