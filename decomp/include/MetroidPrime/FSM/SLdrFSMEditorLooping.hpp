#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorLooping final : public SLdrFSMEditorData {
  int mAnim;
  bool mFaceDirection;
  bool x11_;
  int mMirroring;

  SLdrFSMEditorLooping();
  ~SLdrFSMEditorLooping() override;

  static const SLdrFSMEditorLooping* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorLooping, 0x18);

SLdrFSMEditorLooping* LoadFSMEditorLooping(CInputStream& in, SLdrAllocator& allocator);
