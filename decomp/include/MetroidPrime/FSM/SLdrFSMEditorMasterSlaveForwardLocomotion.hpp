#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorMasterSlaveForwardLocomotion final : public SLdrFSMEditorData {
  int mIdle;
  int mForward;
  int mSlaveIdle;
  int mSlaveForward;
  float mMinSpeed;
  int mMirroring;
  bool mUseAlternatives;
  bool mNeverLoop;

  SLdrFSMEditorMasterSlaveForwardLocomotion();
  ~SLdrFSMEditorMasterSlaveForwardLocomotion() override;

  static const SLdrFSMEditorMasterSlaveForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorMasterSlaveForwardLocomotion, 0x28);

SLdrFSMEditorMasterSlaveForwardLocomotion* LoadFSMEditorMasterSlaveForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
