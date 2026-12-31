#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorTriggerWithDataEnumValue final : public SLdrFSMEditorData {
  CDataEnumValue xc_;

  SLdrFSMEditorTriggerWithDataEnumValue();
  ~SLdrFSMEditorTriggerWithDataEnumValue() override;

  static const SLdrFSMEditorTriggerWithDataEnumValue* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorTriggerWithDataEnumValue, 0x10);

SLdrFSMEditorTriggerWithDataEnumValue* LoadFSMEditorTriggerWithDataEnumValue(CInputStream& in, SLdrAllocator& allocator);
