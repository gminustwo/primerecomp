#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureCondition.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

class CCreatureConditionFacingTarget;

struct SLdrCreatureConditionFacingTarget final : SLdrICreatureCondition {
  SLdrMinMaxDouble mMinMaxDouble;
  float mMaxAngle;
  float mPredictionTime;
  ELdrCreatureCondition_Direction mCreatureCondition_Direction;
  float mMinElevation;
  float mMaxElevation;
  bool mUseMaxAngle;
  bool mPredictPlayer;
  bool mCheckElevation;

  SLdrCreatureConditionFacingTarget();
  SLdrCreatureConditionFacingTarget(SLdrCreatureConditionFacingTarget&& other) = default;
  ~SLdrCreatureConditionFacingTarget() override;
  SLdrCreatureConditionFacingTarget& operator=(SLdrCreatureConditionFacingTarget&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureCondition > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureCondition >& self) const override;
  rstl::auto_ptr< CCreatureConditionFacingTarget > BuildTypedef(const rstl::rc_ptr< SLdrCreatureConditionFacingTarget >& self) const;

  static void Load(SLdrCreatureConditionFacingTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureConditionFacingTarget& from, SLdrCreatureConditionFacingTarget& to);
  static SLdrCreatureConditionFacingTarget MakeCopy(const SLdrCreatureConditionFacingTarget& from);
};
CHECK_SIZEOF(SLdrCreatureConditionFacingTarget, 0x28);
