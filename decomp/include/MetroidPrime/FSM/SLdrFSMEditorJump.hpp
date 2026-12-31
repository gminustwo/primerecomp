#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorJump final : public SLdrFSMEditorData {
  int mLaunch;
  int mArc;
  int mLoop;
  int mLand;
  bool mFaceDirectionLaunch;
  bool mFaceDirectionArc;
  bool mFaceDirectionLoop;
  bool mFaceDirectionLand;
  int mMirroringLaunch;
  int mMirroringArc;
  int mMirroringLoop;
  int mMirroringLand;

  SLdrFSMEditorJump();
  ~SLdrFSMEditorJump() override;

  static const SLdrFSMEditorJump* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorJump, 0x30);

SLdrFSMEditorJump* LoadFSMEditorJump(CInputStream& in, SLdrAllocator& allocator);
