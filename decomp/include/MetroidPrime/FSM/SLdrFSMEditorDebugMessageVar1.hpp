#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "rstl/string.hpp"

struct SLdrFSMEditorDebugMessageVar1 final : public SLdrFSMEditorData {
  bool xc_;
  rstl::string mMessage;
  uint x28_;

  SLdrFSMEditorDebugMessageVar1();
  ~SLdrFSMEditorDebugMessageVar1() override;

  static const SLdrFSMEditorDebugMessageVar1* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorDebugMessageVar1, 0x30);

SLdrFSMEditorDebugMessageVar1* LoadFSMEditorDebugMessageVar1(CInputStream& in, SLdrAllocator& allocator);
