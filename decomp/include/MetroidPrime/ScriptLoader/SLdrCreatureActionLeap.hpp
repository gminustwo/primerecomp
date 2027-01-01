#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreatureAction.hpp"

class CCreatureActionLeap;

struct SLdrCreatureActionLeap final : SLdrICreatureAction {
  SLdrCommonActionData mCommonActionData;
  rstl::rc_ptr< STypedefInterfaceProperties > mCollisionFilter;
  TSLdrVector< rstl::rc_ptr< SLdrICreatureAction > > mFollowUpActions;
  rstl::rc_ptr< STypedefInterfaceProperties > mFollowUpActionSelector;
  uint mActionAnimSet;
  float mJumpHeight;
  float mTargetDistance;
  float mMinDistance;
  float mMaxHeightDifference;
  float mLaunchTime;
  float mPredictionTime;
  float mJumpTime;
  bool mPredictTarget;
  bool mUseJumpTime;

  SLdrCreatureActionLeap();
  SLdrCreatureActionLeap(SLdrCreatureActionLeap&& other) = default;
  ~SLdrCreatureActionLeap() override;
  SLdrCreatureActionLeap& operator=(SLdrCreatureActionLeap&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreatureAction > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreatureAction >& self) const override;
  rstl::auto_ptr< CCreatureActionLeap > BuildTypedef(const rstl::rc_ptr< SLdrCreatureActionLeap >& self) const;

  static void Load(SLdrCreatureActionLeap& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureActionLeap& from, SLdrCreatureActionLeap& to);
  static SLdrCreatureActionLeap MakeCopy(const SLdrCreatureActionLeap& from);
};
CHECK_SIZEOF(SLdrCreatureActionLeap, 0x118);
