#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "rstl/string.hpp"

struct SLdrFSMEditorDebugMessageVar3 final : public SLdrFSMEditorData {
  bool xc_;
  rstl::string mMessage;
  uint x28_;
  uint x2c_;
  uint x30_;

  SLdrFSMEditorDebugMessageVar3();
  ~SLdrFSMEditorDebugMessageVar3() override;

  static const SLdrFSMEditorDebugMessageVar3* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorDebugMessageVar3, 0x38);

SLdrFSMEditorDebugMessageVar3* LoadFSMEditorDebugMessageVar3(CInputStream& in, SLdrAllocator& allocator);
