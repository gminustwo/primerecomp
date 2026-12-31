#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "rstl/string.hpp"

struct SLdrFSMEditorDebugMessage final : public SLdrFSMEditorData {
  bool xc_;
  rstl::string mMessage;

  SLdrFSMEditorDebugMessage();
  ~SLdrFSMEditorDebugMessage() override;

  static const SLdrFSMEditorDebugMessage* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorDebugMessage, 0x28);

SLdrFSMEditorDebugMessage* LoadFSMEditorDebugMessage(CInputStream& in, SLdrAllocator& allocator);
