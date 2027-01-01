#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion final : public SLdrFSMEditorData {
  CFSMParameterData mIdleLeft;
  CFSMParameterData mIdleRight;
  CFSMParameterData mWalkLeft;
  CFSMParameterData mWalkRight;
  CFSMParameterData mRunLeft;
  CFSMParameterData mRunRight;
  CFSMParameterData mSlaveIdleLeft;
  CFSMParameterData mSlaveIdleRight;
  CFSMParameterData mSlaveWalkLeft;
  CFSMParameterData mSlaveWalkRight;
  CFSMParameterData mSlaveRunLeft;
  CFSMParameterData mSlaveRunRight;
  float mMinSpeed;
  float mMinWalkRate;
  float mMaxWalkRate;
  float mMinRunRate;
  float mMinStateTime;
  int mMirroring;

  SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion();
  ~SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion() override;

  static const SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion, 0x388);

SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion* LoadFSMEditorPASMasterSlaveHalfCycleLocomotion(CInputStream& in, SLdrAllocator& allocator);
