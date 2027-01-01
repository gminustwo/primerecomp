#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionSelfAction;

struct SLdrCreatureConditionSelfAction final : SLdrICreatureCondition {
  ELdrActionSequenceAnim mActionSequenceAnim;

  SLdrCreatureConditionSelfAction();
  SLdrCreatureConditionSelfAction(SLdrCreatureConditionSelfAction&& other) = default;
  ~SLdrCreatureConditionSelfAction() override;
  SLdrCreatureConditionSelfAction& operator=(SLdrCreatureConditionSelfAction&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionSelfAction > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionSelfAction >& self) const;

  static void Load(SLdrCreatureConditionSelfAction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionSelfAction& from, SLdrCreatureConditionSelfAction& to);
  static SLdrCreatureConditionSelfAction MakeCopy(const SLdrCreatureConditionSelfAction& from);
};
CHECK_SIZEOF(SLdrCreatureConditionSelfAction, 0x10);
