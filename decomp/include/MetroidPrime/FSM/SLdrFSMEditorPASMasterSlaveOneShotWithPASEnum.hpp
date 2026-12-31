#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMParameterEnum.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum final : public SLdrFSMEditorData {
  CFSMParameterEnum mParameter;
  CFSMParameterData mParameters;
  CFSMParameterData mSlaveParameters;
  bool mFaceDirection;
  bool xa5_;
  int mMirroring;

  SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum();
  ~SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum() override;

  static const SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum, 0xb0);

SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum* LoadFSMEditorPASMasterSlaveOneShotWithPASEnum(CInputStream& in, SLdrAllocator& allocator);
