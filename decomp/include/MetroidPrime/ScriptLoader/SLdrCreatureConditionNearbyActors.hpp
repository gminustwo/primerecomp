#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"
#include "MetroidPrime/ScriptLoader/SLdrNearbyEntityFlags.hpp"

class CCreatureConditionNearbyActors;

struct SLdrCreatureConditionNearbyActors final : SLdrICreatureCondition {
  SLdrNearbyEntityFlags mNearbyEntityFlags;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureCondition > > mConditions;
  ELdrCreatureCondition_Participant mCreatureCondition_Participant;
  int mMinCount;

  SLdrCreatureConditionNearbyActors();
  SLdrCreatureConditionNearbyActors(SLdrCreatureConditionNearbyActors&& other) = default;
  ~SLdrCreatureConditionNearbyActors() override;
  SLdrCreatureConditionNearbyActors& operator=(SLdrCreatureConditionNearbyActors&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionNearbyActors > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionNearbyActors >& self) const;

  static void Load(SLdrCreatureConditionNearbyActors& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionNearbyActors& from, SLdrCreatureConditionNearbyActors& to);
  static SLdrCreatureConditionNearbyActors MakeCopy(const SLdrCreatureConditionNearbyActors& from);
};
CHECK_SIZEOF(SLdrCreatureConditionNearbyActors, 0x40);
