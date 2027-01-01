#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorStateDelayVar final : public SLdrFSMEditorData {
  uint mVariable;

  SLdrFSMEditorStateDelayVar();
  ~SLdrFSMEditorStateDelayVar() override;

  static const SLdrFSMEditorStateDelayVar* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorStateDelayVar, 0x10);

SLdrFSMEditorStateDelayVar* LoadFSMEditorStateDelayVar(CInputStream& in, SLdrAllocator& allocator);
