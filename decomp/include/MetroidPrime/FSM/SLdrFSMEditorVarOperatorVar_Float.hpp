#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorVarOperatorVar_Float final : public SLdrFSMEditorData {
  float xc_;
  float x10_;

  SLdrFSMEditorVarOperatorVar_Float();
  ~SLdrFSMEditorVarOperatorVar_Float() override;

  static const SLdrFSMEditorVarOperatorVar_Float* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorVarOperatorVar_Float, 0x18);

SLdrFSMEditorVarOperatorVar_Float* LoadFSMEditorVarOperatorVar_Float(CInputStream& in, SLdrAllocator& allocator);
