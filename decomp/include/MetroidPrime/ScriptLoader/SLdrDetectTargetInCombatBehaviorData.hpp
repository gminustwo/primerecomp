#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CDetectTargetInCombatBehaviorData;

struct SLdrDetectTargetInCombatBehaviorData final : SLdrICameraBehaviorData {
  TSLdrVector< CDataEnumValue > mScorableTypes;
  float mMinDistance;
  float mMaxDistance;
  float mDelay;

  SLdrDetectTargetInCombatBehaviorData();
  SLdrDetectTargetInCombatBehaviorData(SLdrDetectTargetInCombatBehaviorData&& other) = default;
  ~SLdrDetectTargetInCombatBehaviorData() override;
  SLdrDetectTargetInCombatBehaviorData& operator=(SLdrDetectTargetInCombatBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CDetectTargetInCombatBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrDetectTargetInCombatBehaviorData >& self) const;

  static void Load(SLdrDetectTargetInCombatBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDetectTargetInCombatBehaviorData& from, SLdrDetectTargetInCombatBehaviorData& to);
  static SLdrDetectTargetInCombatBehaviorData MakeCopy(const SLdrDetectTargetInCombatBehaviorData& from);
};
CHECK_SIZEOF(SLdrDetectTargetInCombatBehaviorData, 0x40);
