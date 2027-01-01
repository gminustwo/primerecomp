#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionRecentlyDamagedTarget;

struct SLdrCreatureConditionRecentlyDamagedTarget final : SLdrICreatureCondition {
  float mMaxTime;
  bool mCurrentTargetOnly;

  SLdrCreatureConditionRecentlyDamagedTarget();
  SLdrCreatureConditionRecentlyDamagedTarget(SLdrCreatureConditionRecentlyDamagedTarget&& other) = default;
  ~SLdrCreatureConditionRecentlyDamagedTarget() override;
  SLdrCreatureConditionRecentlyDamagedTarget& operator=(SLdrCreatureConditionRecentlyDamagedTarget&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionRecentlyDamagedTarget > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionRecentlyDamagedTarget >& self) const;

  static void Load(SLdrCreatureConditionRecentlyDamagedTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionRecentlyDamagedTarget& from, SLdrCreatureConditionRecentlyDamagedTarget& to);
  static SLdrCreatureConditionRecentlyDamagedTarget MakeCopy(const SLdrCreatureConditionRecentlyDamagedTarget& from);
};
CHECK_SIZEOF(SLdrCreatureConditionRecentlyDamagedTarget, 0x10);
