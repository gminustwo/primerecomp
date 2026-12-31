#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorCycle final : public SLdrFSMEditorData {
  int mEnter;
  int mCycle;
  int mExit;
  bool mFaceDirection;
  bool x19_;
  int mMirroring;
  bool mBreakWhenOver;

  SLdrFSMEditorCycle();
  ~SLdrFSMEditorCycle() override;

  static const SLdrFSMEditorCycle* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorCycle, 0x28);

SLdrFSMEditorCycle* LoadFSMEditorCycle(CInputStream& in, SLdrAllocator& allocator);
