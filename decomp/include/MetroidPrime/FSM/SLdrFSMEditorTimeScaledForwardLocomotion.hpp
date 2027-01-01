#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorTimeScaledForwardLocomotion final : public SLdrFSMEditorData {
  int mIdle;
  int mWalk;
  int mJog;
  int mRun;
  int mSprint;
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

  SLdrFSMEditorTimeScaledForwardLocomotion();
  ~SLdrFSMEditorTimeScaledForwardLocomotion() override;

  static const SLdrFSMEditorTimeScaledForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorTimeScaledForwardLocomotion, 0x50);

SLdrFSMEditorTimeScaledForwardLocomotion* LoadFSMEditorTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
