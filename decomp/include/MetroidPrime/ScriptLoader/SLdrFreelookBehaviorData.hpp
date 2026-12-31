#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFreeLookDeactivateData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CFreelookBehaviorData;

struct SLdrFreelookBehaviorData final : SLdrICameraBehaviorData {
  CMayaSpline mYawSpeedSpline;
  CMayaSpline mPitchSpline;
  CMayaSpline mHeightSpline;
  SLdrFreeLookDeactivateData mFreeLookDeactivateData;
  SLdrConvergence mConvergence;
  float mDistance;
  bool mCanDeactivate;
  bool mIgnoreLastLookAt;

  SLdrFreelookBehaviorData();
  SLdrFreelookBehaviorData(SLdrFreelookBehaviorData&& other) = default;
  ~SLdrFreelookBehaviorData() override;
  SLdrFreelookBehaviorData& operator=(SLdrFreelookBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CFreelookBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrFreelookBehaviorData >& self) const;

  static void Load(SLdrFreelookBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFreelookBehaviorData& from, SLdrFreelookBehaviorData& to);
  static SLdrFreelookBehaviorData MakeCopy(const SLdrFreelookBehaviorData& from);
};
CHECK_SIZEOF(SLdrFreelookBehaviorData, 0xf0);
