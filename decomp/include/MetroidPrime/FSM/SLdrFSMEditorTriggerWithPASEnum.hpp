#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterEnum.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorTriggerWithPASEnum final : public SLdrFSMEditorData {
  CFSMParameterEnum mParameter;

  SLdrFSMEditorTriggerWithPASEnum();
  ~SLdrFSMEditorTriggerWithPASEnum() override;

  static const SLdrFSMEditorTriggerWithPASEnum* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorTriggerWithPASEnum, 0x18);

SLdrFSMEditorTriggerWithPASEnum* LoadFSMEditorTriggerWithPASEnum(CInputStream& in, SLdrAllocator& allocator);
