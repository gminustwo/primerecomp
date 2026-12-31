#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMParameterEnum.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum final : public SLdrFSMEditorData {
  CFSMParameterEnum mParameter;
  CFSMParameterData mParameters;
  CFSMParameterData mSlaveParameters;
  bool mFaceDirection;
  bool xa5_;
  int mMirroring;

  SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum();
  ~SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum() override;

  static const SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum, 0xb0);

SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum* LoadFSMEditorPASMasterSlaveLoopingWithPASEnum(CInputStream& in, SLdrAllocator& allocator);
