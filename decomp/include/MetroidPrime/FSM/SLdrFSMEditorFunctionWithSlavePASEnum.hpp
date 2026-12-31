#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterEnum.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFunctionWithSlavePASEnum final : public SLdrFSMEditorData {
  CFSMParameterEnum mParameter;

  SLdrFSMEditorFunctionWithSlavePASEnum();
  ~SLdrFSMEditorFunctionWithSlavePASEnum() override;

  static const SLdrFSMEditorFunctionWithSlavePASEnum* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFunctionWithSlavePASEnum, 0x18);

SLdrFSMEditorFunctionWithSlavePASEnum* LoadFSMEditorFunctionWithSlavePASEnum(CInputStream& in, SLdrAllocator& allocator);
