#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFloatValueOperation final : public SLdrFSMEditorData {
  uint mVariable;
  uint mOperation;
  float mValue;

  SLdrFSMEditorFloatValueOperation();
  ~SLdrFSMEditorFloatValueOperation() override;

  static const SLdrFSMEditorFloatValueOperation* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFloatValueOperation, 0x18);

SLdrFSMEditorFloatValueOperation* LoadFSMEditorFloatValueOperation(CInputStream& in, SLdrAllocator& allocator);
