#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFunctionInt1Variable1Variable2 final : public SLdrFSMEditorData {
  uint xc_;
  uint x10_;
  uint x14_;

  SLdrFSMEditorFunctionInt1Variable1Variable2();
  ~SLdrFSMEditorFunctionInt1Variable1Variable2() override;

  static const SLdrFSMEditorFunctionInt1Variable1Variable2* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFunctionInt1Variable1Variable2, 0x18);

SLdrFSMEditorFunctionInt1Variable1Variable2* LoadFSMEditorFunctionInt1Variable1Variable2(CInputStream& in, SLdrAllocator& allocator);
