#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion final : public SLdrFSMEditorData {
  int mIdle;
  int mSlow;
  int mMedium;
  int mFast;
  int mAscend;
  int mDescend;
  int mSlaveIdle;
  int mSlaveSlow;
  int mSlaveMedium;
  int mSlaveFast;
  int mSlaveAscend;
  int mSlaveDescend;
  float mMinSpeed;
  float mMinSlowRate;
  float mMaxSlowRate;
  float mMinMediumRate;
  float mMaxMediumRate;
  float mMinFastRate;
  float mMinStateTime;
  int mMirroring;
  bool mUseAlternatives;
  bool x5d_;

  SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion();
  ~SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion() override;

  static const SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion, 0x60);

SLdrFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion* LoadFSMEditorMasterSlaveFlyerTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
