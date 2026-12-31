#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "rstl/string.hpp"

struct SLdrFSMEditorDebugMessageVar2 final : public SLdrFSMEditorData {
  bool xc_;
  rstl::string mMessage;
  uint x28_;
  uint x2c_;

  SLdrFSMEditorDebugMessageVar2();
  ~SLdrFSMEditorDebugMessageVar2() override;

  static const SLdrFSMEditorDebugMessageVar2* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorDebugMessageVar2, 0x30);

SLdrFSMEditorDebugMessageVar2* LoadFSMEditorDebugMessageVar2(CInputStream& in, SLdrAllocator& allocator);
