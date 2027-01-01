#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionFlags.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionFaction;

struct SLdrCreatureConditionFaction final : SLdrICreatureCondition {
  SLdrFactionFlags mFactionFlags;

  SLdrCreatureConditionFaction();
  SLdrCreatureConditionFaction(SLdrCreatureConditionFaction&& other) = default;
  ~SLdrCreatureConditionFaction() override;
  SLdrCreatureConditionFaction& operator=(SLdrCreatureConditionFaction&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionFaction > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionFaction >& self) const;

  static void Load(SLdrCreatureConditionFaction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionFaction& from, SLdrCreatureConditionFaction& to);
  static SLdrCreatureConditionFaction MakeCopy(const SLdrCreatureConditionFaction& from);
};
CHECK_SIZEOF(SLdrCreatureConditionFaction, 0x70);
