#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAiTargetType.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionActorType;

struct SLdrCreatureConditionActorType final : SLdrICreatureCondition {
  SLdrAiTargetType mAiTargetType;
  bool mIncludeProjectiles;
  bool mIncludeProjectilesThatCannotBeEvaded;

  SLdrCreatureConditionActorType();
  SLdrCreatureConditionActorType(SLdrCreatureConditionActorType&& other) = default;
  ~SLdrCreatureConditionActorType() override;
  SLdrCreatureConditionActorType& operator=(SLdrCreatureConditionActorType&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionActorType > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionActorType >& self) const;

  static void Load(SLdrCreatureConditionActorType& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionActorType& from, SLdrCreatureConditionActorType& to);
  static SLdrCreatureConditionActorType MakeCopy(const SLdrCreatureConditionActorType& from);
};
CHECK_SIZEOF(SLdrCreatureConditionActorType, 0x78);
