#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionRecentlySelectedAction;

struct SLdrCreatureConditionRecentlySelectedAction final : SLdrICreatureCondition {
  CDataEnumValue mAction;
  int mMaxActionsAgo;

  SLdrCreatureConditionRecentlySelectedAction();
  SLdrCreatureConditionRecentlySelectedAction(SLdrCreatureConditionRecentlySelectedAction&& other) = default;
  ~SLdrCreatureConditionRecentlySelectedAction() override;
  SLdrCreatureConditionRecentlySelectedAction& operator=(SLdrCreatureConditionRecentlySelectedAction&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionRecentlySelectedAction > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionRecentlySelectedAction >& self) const;

  static void Load(SLdrCreatureConditionRecentlySelectedAction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionRecentlySelectedAction& from, SLdrCreatureConditionRecentlySelectedAction& to);
  static SLdrCreatureConditionRecentlySelectedAction MakeCopy(const SLdrCreatureConditionRecentlySelectedAction& from);
};
CHECK_SIZEOF(SLdrCreatureConditionRecentlySelectedAction, 0x10);
