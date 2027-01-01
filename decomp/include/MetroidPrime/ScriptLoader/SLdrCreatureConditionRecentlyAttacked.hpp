#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionRecentlyAttacked;

struct SLdrCreatureConditionRecentlyAttacked final : SLdrICreatureCondition {
  float mMaxTime;

  SLdrCreatureConditionRecentlyAttacked();
  SLdrCreatureConditionRecentlyAttacked(SLdrCreatureConditionRecentlyAttacked&& other) = default;
  ~SLdrCreatureConditionRecentlyAttacked() override;
  SLdrCreatureConditionRecentlyAttacked& operator=(SLdrCreatureConditionRecentlyAttacked&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionRecentlyAttacked > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionRecentlyAttacked >& self) const;

  static void Load(SLdrCreatureConditionRecentlyAttacked& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionRecentlyAttacked& from, SLdrCreatureConditionRecentlyAttacked& to);
  static SLdrCreatureConditionRecentlyAttacked MakeCopy(const SLdrCreatureConditionRecentlyAttacked& from);
};
CHECK_SIZEOF(SLdrCreatureConditionRecentlyAttacked, 0x10);
