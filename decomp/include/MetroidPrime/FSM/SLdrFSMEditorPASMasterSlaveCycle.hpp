#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASMasterSlaveCycle final : public SLdrFSMEditorData {
  CFSMParameterData mEnter;
  CFSMParameterData mCycle;
  CFSMParameterData mExit;
  CFSMParameterData mSlaveEnter;
  CFSMParameterData mSlaveCycle;
  CFSMParameterData mSlaveExit;
  bool mFaceDirection;
  bool x1bd_;
  int mMirroring;
  bool mBreakWhenOver;

  SLdrFSMEditorPASMasterSlaveCycle();
  ~SLdrFSMEditorPASMasterSlaveCycle() override;

  static const SLdrFSMEditorPASMasterSlaveCycle* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASMasterSlaveCycle, 0x1c8);

SLdrFSMEditorPASMasterSlaveCycle* LoadFSMEditorPASMasterSlaveCycle(CInputStream& in, SLdrAllocator& allocator);
