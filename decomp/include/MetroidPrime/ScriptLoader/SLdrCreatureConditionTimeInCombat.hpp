#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionTimeInCombat;

struct SLdrCreatureConditionTimeInCombat final : SLdrICreatureCondition {
  ELdrCreatureCondition_Participant mCreatureCondition_Participant;
  ELdrCreatureCondition_ComparisonType mCreatureCondition_ComparisonType;
  float mTime;
  float mMaxTime;
  bool mRandomTime;

  SLdrCreatureConditionTimeInCombat();
  SLdrCreatureConditionTimeInCombat(SLdrCreatureConditionTimeInCombat&& other) = default;
  ~SLdrCreatureConditionTimeInCombat() override;
  SLdrCreatureConditionTimeInCombat& operator=(SLdrCreatureConditionTimeInCombat&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionTimeInCombat > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionTimeInCombat >& self) const;

  static void Load(SLdrCreatureConditionTimeInCombat& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionTimeInCombat& from, SLdrCreatureConditionTimeInCombat& to);
  static SLdrCreatureConditionTimeInCombat MakeCopy(const SLdrCreatureConditionTimeInCombat& from);
};
CHECK_SIZEOF(SLdrCreatureConditionTimeInCombat, 0x20);
