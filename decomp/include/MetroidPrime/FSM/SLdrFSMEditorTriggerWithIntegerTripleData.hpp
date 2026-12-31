#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorTriggerWithIntegerTripleData final : public SLdrFSMEditorData {
  int xc_;
  int x10_;
  int x14_;

  SLdrFSMEditorTriggerWithIntegerTripleData();
  ~SLdrFSMEditorTriggerWithIntegerTripleData() override;

  static const SLdrFSMEditorTriggerWithIntegerTripleData* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorTriggerWithIntegerTripleData, 0x18);

SLdrFSMEditorTriggerWithIntegerTripleData* LoadFSMEditorTriggerWithIntegerTripleData(CInputStream& in, SLdrAllocator& allocator);
