#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CFreelookPitchBehaviorData;

struct SLdrFreelookPitchBehaviorData final : SLdrICameraBehaviorData {
  SLdrConvergence mConvergence;
  float mMinPitch;
  float mMaxPitch;
  float mInitialPitch;

  SLdrFreelookPitchBehaviorData();
  SLdrFreelookPitchBehaviorData(SLdrFreelookPitchBehaviorData&& other) = default;
  ~SLdrFreelookPitchBehaviorData() override;
  SLdrFreelookPitchBehaviorData& operator=(SLdrFreelookPitchBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CFreelookPitchBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrFreelookPitchBehaviorData >& self) const;

  static void Load(SLdrFreelookPitchBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFreelookPitchBehaviorData& from, SLdrFreelookPitchBehaviorData& to);
  static SLdrFreelookPitchBehaviorData MakeCopy(const SLdrFreelookPitchBehaviorData& from);
};
CHECK_SIZEOF(SLdrFreelookPitchBehaviorData, 0x48);
