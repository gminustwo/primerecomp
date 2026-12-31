#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorTriggerWithIntegerReal32Data final : public SLdrFSMEditorData {
  float xc_;
  float x10_;

  SLdrFSMEditorTriggerWithIntegerReal32Data();
  ~SLdrFSMEditorTriggerWithIntegerReal32Data() override;

  static const SLdrFSMEditorTriggerWithIntegerReal32Data* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorTriggerWithIntegerReal32Data, 0x18);

SLdrFSMEditorTriggerWithIntegerReal32Data* LoadFSMEditorTriggerWithIntegerReal32Data(CInputStream& in, SLdrAllocator& allocator);
