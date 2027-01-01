#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorAutoVarFunction final : public SLdrFSMEditorData {
  uint mVariable;

  SLdrFSMEditorAutoVarFunction();
  ~SLdrFSMEditorAutoVarFunction() override;

  static const SLdrFSMEditorAutoVarFunction* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorAutoVarFunction, 0x10);

SLdrFSMEditorAutoVarFunction* LoadFSMEditorAutoVarFunction(CInputStream& in, SLdrAllocator& allocator);
