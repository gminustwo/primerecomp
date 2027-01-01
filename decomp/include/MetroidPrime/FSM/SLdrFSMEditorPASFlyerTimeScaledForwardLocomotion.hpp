#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion final : public SLdrFSMEditorData {
  CFSMParameterData mIdle;
  CFSMParameterData mSlow;
  CFSMParameterData mMedium;
  CFSMParameterData mFast;
  CFSMParameterData mAscend;
  CFSMParameterData mDescend;
  float mMinSpeed;
  float mMinSlowRate;
  float mMaxSlowRate;
  float mMinMediumRate;
  float mMaxMediumRate;
  float mMinFastRate;
  float mMinStateTime;
  int mMirroring;
  bool mUseAlternatives;
  bool x1dd_;

  SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion();
  ~SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion() override;

  static const SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion, 0x1e0);

SLdrFSMEditorPASFlyerTimeScaledForwardLocomotion* LoadFSMEditorPASFlyerTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
