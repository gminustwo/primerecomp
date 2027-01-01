#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFunctionWithIntegerPairData final : public SLdrFSMEditorData {
  int xc_;
  int x10_;

  SLdrFSMEditorFunctionWithIntegerPairData();
  ~SLdrFSMEditorFunctionWithIntegerPairData() override;

  static const SLdrFSMEditorFunctionWithIntegerPairData* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFunctionWithIntegerPairData, 0x18);

SLdrFSMEditorFunctionWithIntegerPairData* LoadFSMEditorFunctionWithIntegerPairData(CInputStream& in, SLdrAllocator& allocator);
