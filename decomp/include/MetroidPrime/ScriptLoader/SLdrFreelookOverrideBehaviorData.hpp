#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFreeLookDeactivateData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CFreelookOverrideBehaviorData;

struct SLdrFreelookOverrideBehaviorData final : SLdrICameraBehaviorData {
  TSLdrVector< rstl::rc_ptr< SLdrICameraBehaviorData > > mBehaviors;
  TSLdrVector< rstl::rc_ptr< SLdrICameraBehaviorData > > mFreelookBehaviors;
  SLdrFreeLookDeactivateData mFreeLookDeactivateData;
  SLdrConvergence mConvergence;
  float mRecenterDelay;

  SLdrFreelookOverrideBehaviorData();
  SLdrFreelookOverrideBehaviorData(SLdrFreelookOverrideBehaviorData&& other) = default;
  ~SLdrFreelookOverrideBehaviorData() override;
  SLdrFreelookOverrideBehaviorData& operator=(SLdrFreelookOverrideBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CFreelookOverrideBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrFreelookOverrideBehaviorData >& self) const;

  static void Load(SLdrFreelookOverrideBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFreelookOverrideBehaviorData& from, SLdrFreelookOverrideBehaviorData& to);
  static SLdrFreelookOverrideBehaviorData MakeCopy(const SLdrFreelookOverrideBehaviorData& from);
};
CHECK_SIZEOF(SLdrFreelookOverrideBehaviorData, 0x98);
