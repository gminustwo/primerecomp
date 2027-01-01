#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorTriggerWithVar final : public SLdrFSMEditorData {
  uint xc_;

  SLdrFSMEditorTriggerWithVar();
  ~SLdrFSMEditorTriggerWithVar() override;

  static const SLdrFSMEditorTriggerWithVar* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorTriggerWithVar, 0x10);

SLdrFSMEditorTriggerWithVar* LoadFSMEditorTriggerWithVar(CInputStream& in, SLdrAllocator& allocator);
