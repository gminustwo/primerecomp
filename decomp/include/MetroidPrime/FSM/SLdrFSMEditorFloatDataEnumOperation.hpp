#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFloatDataEnumOperation final : public SLdrFSMEditorData {
  uint mVariable;
  CDataEnumValue mValue;

  SLdrFSMEditorFloatDataEnumOperation();
  ~SLdrFSMEditorFloatDataEnumOperation() override;

  static const SLdrFSMEditorFloatDataEnumOperation* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFloatDataEnumOperation, 0x18);

SLdrFSMEditorFloatDataEnumOperation* LoadFSMEditorFloatDataEnumOperation(CInputStream& in, SLdrAllocator& allocator);
