#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CFreelookYawBehaviorData;

struct SLdrFreelookYawBehaviorData final : SLdrICameraBehaviorData {
  CMayaSpline mSpline;
  SLdrConvergence mConvergence;

  SLdrFreelookYawBehaviorData();
  SLdrFreelookYawBehaviorData(SLdrFreelookYawBehaviorData&& other) = default;
  ~SLdrFreelookYawBehaviorData() override;
  SLdrFreelookYawBehaviorData& operator=(SLdrFreelookYawBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CFreelookYawBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrFreelookYawBehaviorData >& self) const;

  static void Load(SLdrFreelookYawBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFreelookYawBehaviorData& from, SLdrFreelookYawBehaviorData& to);
  static SLdrFreelookYawBehaviorData MakeCopy(const SLdrFreelookYawBehaviorData& from);
};
CHECK_SIZEOF(SLdrFreelookYawBehaviorData, 0x70);
