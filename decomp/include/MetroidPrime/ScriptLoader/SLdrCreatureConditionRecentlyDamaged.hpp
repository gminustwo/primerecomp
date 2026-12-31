#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionRecentlyDamaged;

struct SLdrCreatureConditionRecentlyDamaged final : SLdrICreatureCondition {
  float mMaxTime;

  SLdrCreatureConditionRecentlyDamaged();
  SLdrCreatureConditionRecentlyDamaged(SLdrCreatureConditionRecentlyDamaged&& other) = default;
  ~SLdrCreatureConditionRecentlyDamaged() override;
  SLdrCreatureConditionRecentlyDamaged& operator=(SLdrCreatureConditionRecentlyDamaged&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionRecentlyDamaged > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionRecentlyDamaged >& self) const;

  static void Load(SLdrCreatureConditionRecentlyDamaged& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionRecentlyDamaged& from, SLdrCreatureConditionRecentlyDamaged& to);
  static SLdrCreatureConditionRecentlyDamaged MakeCopy(const SLdrCreatureConditionRecentlyDamaged& from);
};
CHECK_SIZEOF(SLdrCreatureConditionRecentlyDamaged, 0x10);
