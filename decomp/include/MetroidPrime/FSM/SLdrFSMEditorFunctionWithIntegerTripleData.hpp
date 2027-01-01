#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFunctionWithIntegerTripleData final : public SLdrFSMEditorData {
  int xc_;
  int x10_;
  int x14_;

  SLdrFSMEditorFunctionWithIntegerTripleData();
  ~SLdrFSMEditorFunctionWithIntegerTripleData() override;

  static const SLdrFSMEditorFunctionWithIntegerTripleData* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFunctionWithIntegerTripleData, 0x18);

SLdrFSMEditorFunctionWithIntegerTripleData* LoadFSMEditorFunctionWithIntegerTripleData(CInputStream& in, SLdrAllocator& allocator);
