#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASCycle final : public SLdrFSMEditorData {
  CFSMParameterData mEnter;
  CFSMParameterData mCycle;
  CFSMParameterData mExit;
  bool mFaceDirection;
  bool xe5_;
  int mMirroring;
  bool mBreakWhenOver;

  SLdrFSMEditorPASCycle();
  ~SLdrFSMEditorPASCycle() override;

  static const SLdrFSMEditorPASCycle* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASCycle, 0xf0);

SLdrFSMEditorPASCycle* LoadFSMEditorPASCycle(CInputStream& in, SLdrAllocator& allocator);
