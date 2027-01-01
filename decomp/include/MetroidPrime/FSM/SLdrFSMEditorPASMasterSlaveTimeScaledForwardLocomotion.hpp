#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion final : public SLdrFSMEditorData {
  CFSMParameterData mIdle;
  CFSMParameterData mWalk;
  CFSMParameterData mJog;
  CFSMParameterData mRun;
  CFSMParameterData mSprint;
  CFSMParameterData mSlaveIdle;
  CFSMParameterData mSlaveWalk;
  CFSMParameterData mSlaveJog;
  CFSMParameterData mSlaveRun;
  CFSMParameterData mSlaveSprint;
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

  SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion();
  ~SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion() override;

  static const SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion, 0x308);

SLdrFSMEditorPASMasterSlaveTimeScaledForwardLocomotion* LoadFSMEditorPASMasterSlaveTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
