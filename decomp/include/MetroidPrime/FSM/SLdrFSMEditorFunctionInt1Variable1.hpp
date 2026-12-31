#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFunctionInt1Variable1 final : public SLdrFSMEditorData {
  uint xc_;
  uint x10_;

  SLdrFSMEditorFunctionInt1Variable1();
  ~SLdrFSMEditorFunctionInt1Variable1() override;

  static const SLdrFSMEditorFunctionInt1Variable1* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFunctionInt1Variable1, 0x18);

SLdrFSMEditorFunctionInt1Variable1* LoadFSMEditorFunctionInt1Variable1(CInputStream& in, SLdrAllocator& allocator);
