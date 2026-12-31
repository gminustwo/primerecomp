#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorMasterSlaveFlyerForwardLocomotion final : public SLdrFSMEditorData {
  int mIdle;
  int mForward;
  int mAscend;
  int mDescend;
  int mSlaveIdle;
  int mSlaveForward;
  int mSlaveAscend;
  int mSlaveDescend;
  float mMinSpeed;
  int mMirroring;
  bool mUseAlternatives;
  bool x35_;

  SLdrFSMEditorMasterSlaveFlyerForwardLocomotion();
  ~SLdrFSMEditorMasterSlaveFlyerForwardLocomotion() override;

  static const SLdrFSMEditorMasterSlaveFlyerForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorMasterSlaveFlyerForwardLocomotion, 0x38);

SLdrFSMEditorMasterSlaveFlyerForwardLocomotion* LoadFSMEditorMasterSlaveFlyerForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
