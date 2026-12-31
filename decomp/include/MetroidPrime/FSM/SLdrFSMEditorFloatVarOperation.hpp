#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFloatVarOperation final : public SLdrFSMEditorData {
  uint mVariable;
  uint mOperation;
  uint mOtherVariable;

  SLdrFSMEditorFloatVarOperation();
  ~SLdrFSMEditorFloatVarOperation() override;

  static const SLdrFSMEditorFloatVarOperation* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFloatVarOperation, 0x18);

SLdrFSMEditorFloatVarOperation* LoadFSMEditorFloatVarOperation(CInputStream& in, SLdrAllocator& allocator);
