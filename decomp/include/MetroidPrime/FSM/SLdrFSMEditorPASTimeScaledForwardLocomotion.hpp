#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASTimeScaledForwardLocomotion final : public SLdrFSMEditorData {
  CFSMParameterData mIdle;
  CFSMParameterData mWalk;
  CFSMParameterData mJog;
  CFSMParameterData mRun;
  CFSMParameterData mSprint;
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

  SLdrFSMEditorPASTimeScaledForwardLocomotion();
  ~SLdrFSMEditorPASTimeScaledForwardLocomotion() override;

  static const SLdrFSMEditorPASTimeScaledForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASTimeScaledForwardLocomotion, 0x1a0);

SLdrFSMEditorPASTimeScaledForwardLocomotion* LoadFSMEditorPASTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
