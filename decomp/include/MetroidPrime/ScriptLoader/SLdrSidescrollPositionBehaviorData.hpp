#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CSidescrollPositionBehaviorData;

struct SLdrSidescrollPositionBehaviorData final : SLdrICameraBehaviorData {
  rstl::rc_ptr< STypedefInterfaceProperties > mHorizontalBehavior;
  rstl::rc_ptr< STypedefInterfaceProperties > mVerticalBehavior;

  SLdrSidescrollPositionBehaviorData();
  SLdrSidescrollPositionBehaviorData(SLdrSidescrollPositionBehaviorData&& other) = default;
  ~SLdrSidescrollPositionBehaviorData() override;
  SLdrSidescrollPositionBehaviorData& operator=(SLdrSidescrollPositionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CSidescrollPositionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrSidescrollPositionBehaviorData >& self) const;

  static void Load(SLdrSidescrollPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSidescrollPositionBehaviorData& from, SLdrSidescrollPositionBehaviorData& to);
  static SLdrSidescrollPositionBehaviorData MakeCopy(const SLdrSidescrollPositionBehaviorData& from);
};
CHECK_SIZEOF(SLdrSidescrollPositionBehaviorData, 0x28);
