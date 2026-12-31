#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion final : public SLdrFSMEditorData {
  CFSMParameterData mIdle;
  CFSMParameterData mForward;
  CFSMParameterData mAscend;
  CFSMParameterData mDescend;
  CFSMParameterData mSlaveIdle;
  CFSMParameterData mSlaveForward;
  CFSMParameterData mSlaveAscend;
  CFSMParameterData mSlaveDescend;
  float mMinSpeed;
  int mMirroring;
  bool mUseAlternatives;
  bool x255_;

  SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion();
  ~SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion() override;

  static const SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion, 0x258);

SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion* LoadFSMEditorPASMasterSlaveFlyerForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
