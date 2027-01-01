#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorMasterSlaveOneShot final : public SLdrFSMEditorData {
  int mAnim;
  int mSlaveAnim;
  bool mFaceDirection;
  bool x15_;
  int mMirroring;

  SLdrFSMEditorMasterSlaveOneShot();
  ~SLdrFSMEditorMasterSlaveOneShot() override;

  static const SLdrFSMEditorMasterSlaveOneShot* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorMasterSlaveOneShot, 0x20);

SLdrFSMEditorMasterSlaveOneShot* LoadFSMEditorMasterSlaveOneShot(CInputStream& in, SLdrAllocator& allocator);
