#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterEnum.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFunctionWithPASEnum final : public SLdrFSMEditorData {
  CFSMParameterEnum mParameter;

  SLdrFSMEditorFunctionWithPASEnum();
  ~SLdrFSMEditorFunctionWithPASEnum() override;

  static const SLdrFSMEditorFunctionWithPASEnum* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFunctionWithPASEnum, 0x18);

SLdrFSMEditorFunctionWithPASEnum* LoadFSMEditorFunctionWithPASEnum(CInputStream& in, SLdrAllocator& allocator);
