#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionHealthDamagePreventedByArmor;

struct SLdrCreatureConditionHealthDamagePreventedByArmor final : SLdrICreatureCondition {
  ELdrCreatureCondition_ComparisonType mCreatureCondition_ComparisonType;
  float mValue;
  bool mIsFraction;

  SLdrCreatureConditionHealthDamagePreventedByArmor();
  SLdrCreatureConditionHealthDamagePreventedByArmor(SLdrCreatureConditionHealthDamagePreventedByArmor&& other) = default;
  ~SLdrCreatureConditionHealthDamagePreventedByArmor() override;
  SLdrCreatureConditionHealthDamagePreventedByArmor& operator=(SLdrCreatureConditionHealthDamagePreventedByArmor&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionHealthDamagePreventedByArmor > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionHealthDamagePreventedByArmor >& self) const;

  static void Load(SLdrCreatureConditionHealthDamagePreventedByArmor& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionHealthDamagePreventedByArmor& from, SLdrCreatureConditionHealthDamagePreventedByArmor& to);
  static SLdrCreatureConditionHealthDamagePreventedByArmor MakeCopy(const SLdrCreatureConditionHealthDamagePreventedByArmor& from);
};
CHECK_SIZEOF(SLdrCreatureConditionHealthDamagePreventedByArmor, 0x18);
