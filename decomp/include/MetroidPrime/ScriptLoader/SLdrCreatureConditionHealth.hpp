#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionHealth;

struct SLdrCreatureConditionHealth final : SLdrICreatureCondition {
  ELdrCreatureCondition_Participant mCreatureCondition_Participant;
  ELdrCreatureCondition_ComparisonType mCreatureCondition_ComparisonType;
  float mValue;
  bool mIsFraction;

  SLdrCreatureConditionHealth();
  SLdrCreatureConditionHealth(SLdrCreatureConditionHealth&& other) = default;
  ~SLdrCreatureConditionHealth() override;
  SLdrCreatureConditionHealth& operator=(SLdrCreatureConditionHealth&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionHealth > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionHealth >& self) const;

  static void Load(SLdrCreatureConditionHealth& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionHealth& from, SLdrCreatureConditionHealth& to);
  static SLdrCreatureConditionHealth MakeCopy(const SLdrCreatureConditionHealth& from);
};
CHECK_SIZEOF(SLdrCreatureConditionHealth, 0x18);
