#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASMasterSlaveForwardLocomotion final : public SLdrFSMEditorData {
  CFSMParameterData mIdle;
  CFSMParameterData mForward;
  CFSMParameterData mSlaveIdle;
  CFSMParameterData mSlaveForward;
  float mMinSpeed;
  int mMirroring;
  bool mUseAlternatives;
  bool mNeverLoop;

  SLdrFSMEditorPASMasterSlaveForwardLocomotion();
  ~SLdrFSMEditorPASMasterSlaveForwardLocomotion() override;

  static const SLdrFSMEditorPASMasterSlaveForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASMasterSlaveForwardLocomotion, 0x138);

SLdrFSMEditorPASMasterSlaveForwardLocomotion* LoadFSMEditorPASMasterSlaveForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
