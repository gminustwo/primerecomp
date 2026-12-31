#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

class CCreatureConditionRecentlyTurned;

struct SLdrCreatureConditionRecentlyTurned final : SLdrICreatureCondition {
  SLdrMinMaxDouble mMinMaxDouble;
  float mMaxTime;

  SLdrCreatureConditionRecentlyTurned();
  SLdrCreatureConditionRecentlyTurned(SLdrCreatureConditionRecentlyTurned&& other) = default;
  ~SLdrCreatureConditionRecentlyTurned() override;
  SLdrCreatureConditionRecentlyTurned& operator=(SLdrCreatureConditionRecentlyTurned&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionRecentlyTurned > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionRecentlyTurned >& self) const;

  static void Load(SLdrCreatureConditionRecentlyTurned& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionRecentlyTurned& from, SLdrCreatureConditionRecentlyTurned& to);
  static SLdrCreatureConditionRecentlyTurned MakeCopy(const SLdrCreatureConditionRecentlyTurned& from);
};
CHECK_SIZEOF(SLdrCreatureConditionRecentlyTurned, 0x18);
