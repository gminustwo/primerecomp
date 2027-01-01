#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorMasterSlaveJump final : public SLdrFSMEditorData {
  int mLaunch;
  int mArc;
  int mLoop;
  int mLand;
  int mSlaveLaunch;
  int mSlaveArc;
  int mSlaveLoop;
  int mSlaveLand;
  bool mFaceDirectionLaunch;
  bool mFaceDirectionArc;
  bool mFaceDirectionLoop;
  bool mFaceDirectionLand;
  int mMirroringLaunch;
  int mMirroringArc;
  int mMirroringLoop;
  int mMirroringLand;

  SLdrFSMEditorMasterSlaveJump();
  ~SLdrFSMEditorMasterSlaveJump() override;

  static const SLdrFSMEditorMasterSlaveJump* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorMasterSlaveJump, 0x40);

SLdrFSMEditorMasterSlaveJump* LoadFSMEditorMasterSlaveJump(CInputStream& in, SLdrAllocator& allocator);
