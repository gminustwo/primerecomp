#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASMasterSlaveLooping final : public SLdrFSMEditorData {
  CFSMParameterData mParameters;
  CFSMParameterData mSlaveParameters;
  bool mFaceDirection;
  bool x9d_;
  int mMirroring;

  SLdrFSMEditorPASMasterSlaveLooping();
  ~SLdrFSMEditorPASMasterSlaveLooping() override;

  static const SLdrFSMEditorPASMasterSlaveLooping* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASMasterSlaveLooping, 0xa8);

SLdrFSMEditorPASMasterSlaveLooping* LoadFSMEditorPASMasterSlaveLooping(CInputStream& in, SLdrAllocator& allocator);
