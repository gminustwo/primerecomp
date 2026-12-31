#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASJump final : public SLdrFSMEditorData {
  CFSMParameterData mLaunch;
  CFSMParameterData mArc;
  CFSMParameterData mLoop;
  CFSMParameterData mLand;
  bool mFaceDirectionLaunch;
  bool mFaceDirectionArc;
  bool mFaceDirectionLoop;
  bool mFaceDirectionLand;
  int mMirroringLaunch;
  int mMirroringArc;
  int mMirroringLoop;
  int mMirroringLand;

  SLdrFSMEditorPASJump();
  ~SLdrFSMEditorPASJump() override;

  static const SLdrFSMEditorPASJump* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASJump, 0x140);

SLdrFSMEditorPASJump* LoadFSMEditorPASJump(CInputStream& in, SLdrAllocator& allocator);
