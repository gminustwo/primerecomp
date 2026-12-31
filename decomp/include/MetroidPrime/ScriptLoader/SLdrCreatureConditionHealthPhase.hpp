#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionHealthPhase;

struct SLdrCreatureConditionHealthPhase final : SLdrICreatureCondition {
  ELdrCreatureCondition_Participant mCreatureCondition_Participant;
  ELdrCreatureCondition_ComparisonType mCreatureCondition_ComparisonType;
  int mPhase;

  SLdrCreatureConditionHealthPhase();
  SLdrCreatureConditionHealthPhase(SLdrCreatureConditionHealthPhase&& other) = default;
  ~SLdrCreatureConditionHealthPhase() override;
  SLdrCreatureConditionHealthPhase& operator=(SLdrCreatureConditionHealthPhase&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionHealthPhase > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionHealthPhase >& self) const;

  static void Load(SLdrCreatureConditionHealthPhase& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionHealthPhase& from, SLdrCreatureConditionHealthPhase& to);
  static SLdrCreatureConditionHealthPhase MakeCopy(const SLdrCreatureConditionHealthPhase& from);
};
CHECK_SIZEOF(SLdrCreatureConditionHealthPhase, 0x18);
