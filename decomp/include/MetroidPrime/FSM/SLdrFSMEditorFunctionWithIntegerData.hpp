#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFunctionWithIntegerData final : public SLdrFSMEditorData {
  int xc_;

  SLdrFSMEditorFunctionWithIntegerData();
  ~SLdrFSMEditorFunctionWithIntegerData() override;

  static const SLdrFSMEditorFunctionWithIntegerData* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFunctionWithIntegerData, 0x10);

SLdrFSMEditorFunctionWithIntegerData* LoadFSMEditorFunctionWithIntegerData(CInputStream& in, SLdrAllocator& allocator);
