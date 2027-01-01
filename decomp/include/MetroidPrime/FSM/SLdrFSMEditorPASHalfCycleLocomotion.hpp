#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASHalfCycleLocomotion final : public SLdrFSMEditorData {
  CFSMParameterData mIdleLeft;
  CFSMParameterData mIdleRight;
  CFSMParameterData mWalkLeft;
  CFSMParameterData mWalkRight;
  CFSMParameterData mRunLeft;
  CFSMParameterData mRunRight;
  float mMinSpeed;
  float mMinWalkRate;
  float mMaxWalkRate;
  float mMinRunRate;
  float mMinStateTime;
  int mMirroring;

  SLdrFSMEditorPASHalfCycleLocomotion();
  ~SLdrFSMEditorPASHalfCycleLocomotion() override;

  static const SLdrFSMEditorPASHalfCycleLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASHalfCycleLocomotion, 0x1d8);

SLdrFSMEditorPASHalfCycleLocomotion* LoadFSMEditorPASHalfCycleLocomotion(CInputStream& in, SLdrAllocator& allocator);
