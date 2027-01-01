#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorMasterSlaveLooping final : public SLdrFSMEditorData {
  int mAnim;
  int mSlaveAnim;
  bool mFaceDirection;
  bool x15_;
  int mMirroring;

  SLdrFSMEditorMasterSlaveLooping();
  ~SLdrFSMEditorMasterSlaveLooping() override;

  static const SLdrFSMEditorMasterSlaveLooping* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorMasterSlaveLooping, 0x20);

SLdrFSMEditorMasterSlaveLooping* LoadFSMEditorMasterSlaveLooping(CInputStream& in, SLdrAllocator& allocator);
