#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFSMVariableOverride.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureActionExternalFSM;

struct SLdrCreatureActionExternalFSM final : SLdrICreatureAction {
  SLdrCommonActionData mCommonActionData;
  CObjectId mStateMachine;
  rstl::string mSubFlowName;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > mConditions;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > > mFollowUpActions;
  rstl::rc_ptr< STypedefInterfaceProperties > mFollowUpActionSelector;
  TSLdrVector< CDataEnumValue > x130_;
  TSLdrVector< SLdrFSMVariableOverride > mVariableOverrides;
  uint mActionAnimSet;

  SLdrCreatureActionExternalFSM();
  SLdrCreatureActionExternalFSM(SLdrCreatureActionExternalFSM&& other) = default;
  ~SLdrCreatureActionExternalFSM() override;
  SLdrCreatureActionExternalFSM& operator=(SLdrCreatureActionExternalFSM&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureAction > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureAction >& self) const override;
  rstl::auto_ptr< CCreatureActionExternalFSM > BuildTypedef(const rstl::rc_ptr< SLdrCreatureActionExternalFSM >& self) const;

  static void Load(SLdrCreatureActionExternalFSM& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionExternalFSM& from, SLdrCreatureActionExternalFSM& to);
  static SLdrCreatureActionExternalFSM MakeCopy(const SLdrCreatureActionExternalFSM& from);
};
CHECK_SIZEOF(SLdrCreatureActionExternalFSM, 0x188);
