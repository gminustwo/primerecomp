#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASMasterSlaveOneShot final : public SLdrFSMEditorData {
  CFSMParameterData mParameters;
  CFSMParameterData mSlaveParameters;
  bool mFaceDirection;
  bool x9d_;
  int mMirroring;

  SLdrFSMEditorPASMasterSlaveOneShot();
  ~SLdrFSMEditorPASMasterSlaveOneShot() override;

  static const SLdrFSMEditorPASMasterSlaveOneShot* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASMasterSlaveOneShot, 0xa8);

SLdrFSMEditorPASMasterSlaveOneShot* LoadFSMEditorPASMasterSlaveOneShot(CInputStream& in, SLdrAllocator& allocator);
