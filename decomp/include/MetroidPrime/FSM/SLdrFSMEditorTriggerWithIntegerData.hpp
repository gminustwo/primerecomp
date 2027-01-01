#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorTriggerWithIntegerData final : public SLdrFSMEditorData {
  int mValue;

  SLdrFSMEditorTriggerWithIntegerData();
  ~SLdrFSMEditorTriggerWithIntegerData() override;

  static const SLdrFSMEditorTriggerWithIntegerData* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorTriggerWithIntegerData, 0x10);

SLdrFSMEditorTriggerWithIntegerData* LoadFSMEditorTriggerWithIntegerData(CInputStream& in, SLdrAllocator& allocator);
