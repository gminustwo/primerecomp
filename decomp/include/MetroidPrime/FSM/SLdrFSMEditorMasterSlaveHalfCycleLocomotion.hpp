#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorMasterSlaveHalfCycleLocomotion final : public SLdrFSMEditorData {
  int mIdleLeft;
  int mIdleRight;
  int mWalkLeft;
  int mWalkRight;
  int mRunLeft;
  int mRunRight;
  int mSlaveIdleLeft;
  int mSlaveIdleRight;
  int mSlaveWalkLeft;
  int mSlaveWalkRight;
  int mSlaveRunLeft;
  int mSlaveRunRight;
  float mMinSpeed;
  float mMinWalkRate;
  float mMaxWalkRate;
  float mMinRunRate;
  float mMinStateTime;
  int mMirroring;

  SLdrFSMEditorMasterSlaveHalfCycleLocomotion();
  ~SLdrFSMEditorMasterSlaveHalfCycleLocomotion() override;

  static const SLdrFSMEditorMasterSlaveHalfCycleLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorMasterSlaveHalfCycleLocomotion, 0x58);

SLdrFSMEditorMasterSlaveHalfCycleLocomotion* LoadFSMEditorMasterSlaveHalfCycleLocomotion(CInputStream& in, SLdrAllocator& allocator);
