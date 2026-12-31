#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CSidescrollerTrackingBehaviorData;

struct SLdrSidescrollerTrackingBehaviorData final : SLdrICameraBehaviorData {
  ELdrSidescrollTrackingPriority mSidescrollTrackingPriority;
  bool mUseSecondaryBounds;
  bool mIgnorePrimaryTargets;

  SLdrSidescrollerTrackingBehaviorData();
  SLdrSidescrollerTrackingBehaviorData(SLdrSidescrollerTrackingBehaviorData&& other) = default;
  ~SLdrSidescrollerTrackingBehaviorData() override;
  SLdrSidescrollerTrackingBehaviorData& operator=(SLdrSidescrollerTrackingBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CSidescrollerTrackingBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrSidescrollerTrackingBehaviorData >& self) const;

  static void Load(SLdrSidescrollerTrackingBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSidescrollerTrackingBehaviorData& from, SLdrSidescrollerTrackingBehaviorData& to);
  static SLdrSidescrollerTrackingBehaviorData MakeCopy(const SLdrSidescrollerTrackingBehaviorData& from);
};
CHECK_SIZEOF(SLdrSidescrollerTrackingBehaviorData, 0x10);
