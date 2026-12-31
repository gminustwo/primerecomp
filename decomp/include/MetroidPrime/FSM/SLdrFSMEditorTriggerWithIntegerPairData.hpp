#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorTriggerWithIntegerPairData final : public SLdrFSMEditorData {
  int xc_;
  int x10_;

  SLdrFSMEditorTriggerWithIntegerPairData();
  ~SLdrFSMEditorTriggerWithIntegerPairData() override;

  static const SLdrFSMEditorTriggerWithIntegerPairData* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorTriggerWithIntegerPairData, 0x18);

SLdrFSMEditorTriggerWithIntegerPairData* LoadFSMEditorTriggerWithIntegerPairData(CInputStream& in, SLdrAllocator& allocator);
