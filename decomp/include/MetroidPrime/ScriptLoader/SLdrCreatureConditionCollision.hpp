#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"

class CCreatureConditionCollision;

struct SLdrCreatureConditionCollision final : SLdrICreatureCondition {
  rstl::rc_ptr< STypedefInterfaceProperties > mShape;
  SLdrCollisionFilters mIncludeFilters;
  SLdrCollisionFilters mExcludeFilters;
  CVector3f mDirection;
  ELdrCreatureCondition_Direction mCreatureCondition_Direction;
  float mDistance;
  float mDistanceFromTarget;
  bool mSweep;
  bool mUpToTarget;

  SLdrCreatureConditionCollision();
  SLdrCreatureConditionCollision(SLdrCreatureConditionCollision&& other) = default;
  ~SLdrCreatureConditionCollision() override;
  SLdrCreatureConditionCollision& operator=(SLdrCreatureConditionCollision&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionCollision > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionCollision >& self) const;

  static void Load(SLdrCreatureConditionCollision& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionCollision& from, SLdrCreatureConditionCollision& to);
  static SLdrCreatureConditionCollision MakeCopy(const SLdrCreatureConditionCollision& from);
};
CHECK_SIZEOF(SLdrCreatureConditionCollision, 0x60);
