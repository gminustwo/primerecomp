#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorMasterSlaveTimeScaledForwardLocomotion final : public SLdrFSMEditorData {
  int mIdle;
  int mWalk;
  int mJog;
  int mRun;
  int mSprint;
  int mSlaveIdle;
  int mSlaveWalk;
  int mSlaveJog;
  int mSlaveRun;
  int mSlaveSprint;
  float mMinSpeed;
  float mMinWalkRate;
  float mMaxWalkRate;
  float mMinJogRate;
  float mMaxJogRate;
  float mMinRunRate;
  float mMaxRunRate;
  float mMinSprintRate;
  float mMinStateTime;
  int mMirroring;
  bool mUseAlternatives;
  bool mScaleSpeed;
  bool mNeverLoop;

  SLdrFSMEditorMasterSlaveTimeScaledForwardLocomotion();
  ~SLdrFSMEditorMasterSlaveTimeScaledForwardLocomotion() override;

  static const SLdrFSMEditorMasterSlaveTimeScaledForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorMasterSlaveTimeScaledForwardLocomotion, 0x60);

SLdrFSMEditorMasterSlaveTimeScaledForwardLocomotion* LoadFSMEditorMasterSlaveTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
