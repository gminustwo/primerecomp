#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAttackTypeTo4CC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIActorModuleData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRuleConditionTo4CC.hpp"

class CCreatureRuleSetData;

struct SLdrCreatureRuleSetData final : SLdrIActorModuleData {
  TSLdrVector< SLdrAttackTypeTo4CC > mSelfAttackTypes;
  TSLdrVector< SLdrAttackTypeTo4CC > mOtherAttackTypes;
  TSLdrVector< SLdrRuleConditionTo4CC > mRuleConditions;

  SLdrCreatureRuleSetData();
  SLdrCreatureRuleSetData(SLdrCreatureRuleSetData&& other) = default;
  ~SLdrCreatureRuleSetData() override;
  SLdrCreatureRuleSetData& operator=(SLdrCreatureRuleSetData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IActorModuleData > BuildTypedefInterface(const rstl::rc_ptr< SLdrIActorModuleData >& self) const override;
  rstl::auto_ptr< CCreatureRuleSetData > BuildTypedef(const rstl::rc_ptr< SLdrCreatureRuleSetData >& self) const;

  static void Load(SLdrCreatureRuleSetData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureRuleSetData& from, SLdrCreatureRuleSetData& to);
  static SLdrCreatureRuleSetData MakeCopy(const SLdrCreatureRuleSetData& from);
};
CHECK_SIZEOF(SLdrCreatureRuleSetData, 0x80);
