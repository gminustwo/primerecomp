#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorMasterSlaveCycle final : public SLdrFSMEditorData {
  int mEnter;
  int mCycle;
  int mExit;
  int mSlaveEnter;
  int mSlaveCycle;
  int mSlaveExit;
  bool mFaceDirection;
  bool x25_;
  int mMirroring;
  bool mBreakWhenOver;

  SLdrFSMEditorMasterSlaveCycle();
  ~SLdrFSMEditorMasterSlaveCycle() override;

  static const SLdrFSMEditorMasterSlaveCycle* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorMasterSlaveCycle, 0x30);

SLdrFSMEditorMasterSlaveCycle* LoadFSMEditorMasterSlaveCycle(CInputStream& in, SLdrAllocator& allocator);
