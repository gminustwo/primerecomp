#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFlyerTimeScaledForwardLocomotion final : public SLdrFSMEditorData {
  int mIdle;
  int mSlow;
  int mMedium;
  int mFast;
  int mAscend;
  int mDescend;
  float mMinSpeed;
  float mMinSlowRate;
  float mMaxSlowRate;
  float mMinMediumRate;
  float mMaxMediumRate;
  float mMinFastRate;
  float mMinStateTime;
  int mMirroring;
  bool mUseAlternatives;
  bool x45_;

  SLdrFSMEditorFlyerTimeScaledForwardLocomotion();
  ~SLdrFSMEditorFlyerTimeScaledForwardLocomotion() override;

  static const SLdrFSMEditorFlyerTimeScaledForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFlyerTimeScaledForwardLocomotion, 0x48);

SLdrFSMEditorFlyerTimeScaledForwardLocomotion* LoadFSMEditorFlyerTimeScaledForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
