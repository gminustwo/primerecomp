#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFunctionWithDataEnumValue final : public SLdrFSMEditorData {
  CDataEnumValue xc_;

  SLdrFSMEditorFunctionWithDataEnumValue();
  ~SLdrFSMEditorFunctionWithDataEnumValue() override;

  static const SLdrFSMEditorFunctionWithDataEnumValue* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFunctionWithDataEnumValue, 0x10);

SLdrFSMEditorFunctionWithDataEnumValue* LoadFSMEditorFunctionWithDataEnumValue(CInputStream& in, SLdrAllocator& allocator);
