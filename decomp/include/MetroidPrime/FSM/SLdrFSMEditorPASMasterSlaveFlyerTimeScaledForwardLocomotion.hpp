#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion final : public SLdrFSMEditorData {
  CFSMParameterData mIdle;
  CFSMParameterData mSlow;
  CFSMParameterData mMedium;
  CFSMParameterData mFast;
  CFSMParameterData mAscend;
  CFSMParameterData mDescend;
  CFSMParameterData mSlaveIdle;
  CFSMParameterData mSlaveSlow;
  CFSMParameterData mSlaveMedium;
  CFSMParameterData mSlaveFast;
  CFSMParameterData mSlaveAscend;
  CFSMParameterData mSlaveDescend;
  float mMinSpeed;
  float mMinSlowRate;
  float mMaxSlowRate;
  float mMinMediumRate;
  float mMaxMediumRate;
  float mMinFastRate;
  float mMinStateTime;
  int mMirroring;
  bool mUseAlternatives;
  bool x38d_;

  SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion();
  ~SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion() override;

  static const SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion, 0x390);

SLdrFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion* LoadFSMEditorPASMasterSlaveFlyerTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
