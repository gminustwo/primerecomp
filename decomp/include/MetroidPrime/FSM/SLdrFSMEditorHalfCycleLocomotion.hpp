#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorHalfCycleLocomotion final : public SLdrFSMEditorData {
  int mIdleLeft;
  int mIdleRight;
  int mWalkLeft;
  int mWalkRight;
  int mRunLeft;
  int mRunRight;
  float mMinSpeed;
  float mMinWalkRate;
  float mMaxWalkRate;
  float mMinRunRate;
  float mMinStateTime;
  int mMirroring;

  SLdrFSMEditorHalfCycleLocomotion();
  ~SLdrFSMEditorHalfCycleLocomotion() override;

  static const SLdrFSMEditorHalfCycleLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorHalfCycleLocomotion, 0x40);

SLdrFSMEditorHalfCycleLocomotion* LoadFSMEditorHalfCycleLocomotion(CInputStream& in, SLdrAllocator& allocator);
