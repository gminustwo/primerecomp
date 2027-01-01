#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CPrimaryTargetTrackingBehaviorData;

struct SLdrPrimaryTargetTrackingBehaviorData final : SLdrICameraBehaviorData {
  bool mStopOnNewTarget;

  SLdrPrimaryTargetTrackingBehaviorData();
  SLdrPrimaryTargetTrackingBehaviorData(SLdrPrimaryTargetTrackingBehaviorData&& other) = default;
  ~SLdrPrimaryTargetTrackingBehaviorData() override;
  SLdrPrimaryTargetTrackingBehaviorData& operator=(SLdrPrimaryTargetTrackingBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CPrimaryTargetTrackingBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrPrimaryTargetTrackingBehaviorData >& self) const;

  static void Load(SLdrPrimaryTargetTrackingBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPrimaryTargetTrackingBehaviorData& from, SLdrPrimaryTargetTrackingBehaviorData& to);
  static SLdrPrimaryTargetTrackingBehaviorData MakeCopy(const SLdrPrimaryTargetTrackingBehaviorData& from);
};
CHECK_SIZEOF(SLdrPrimaryTargetTrackingBehaviorData, 0x10);
