#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorTriggerWithReal32Data final : public SLdrFSMEditorData {
  float mValue;

  SLdrFSMEditorTriggerWithReal32Data();
  ~SLdrFSMEditorTriggerWithReal32Data() override;

  static const SLdrFSMEditorTriggerWithReal32Data* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorTriggerWithReal32Data, 0x10);

SLdrFSMEditorTriggerWithReal32Data* LoadFSMEditorTriggerWithReal32Data(CInputStream& in, SLdrAllocator& allocator);
