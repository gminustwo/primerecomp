#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASMasterSlaveJump final : public SLdrFSMEditorData {
  CFSMParameterData mLaunch;
  CFSMParameterData mArc;
  CFSMParameterData mLoop;
  CFSMParameterData mLand;
  CFSMParameterData mSlaveLaunch;
  CFSMParameterData mSlaveArc;
  CFSMParameterData mSlaveLoop;
  CFSMParameterData mSlaveLand;
  bool mFaceDirectionLaunch;
  bool mFaceDirectionArc;
  bool mFaceDirectionLoop;
  bool mFaceDirectionLand;
  int mMirroringLaunch;
  int mMirroringArc;
  int mMirroringLoop;
  int mMirroringLand;

  SLdrFSMEditorPASMasterSlaveJump();
  ~SLdrFSMEditorPASMasterSlaveJump() override;

  static const SLdrFSMEditorPASMasterSlaveJump* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASMasterSlaveJump, 0x260);

SLdrFSMEditorPASMasterSlaveJump* LoadFSMEditorPASMasterSlaveJump(CInputStream& in, SLdrAllocator& allocator);
