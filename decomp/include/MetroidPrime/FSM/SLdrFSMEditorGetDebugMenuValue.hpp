#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"
#include "rstl/string.hpp"

struct SLdrFSMEditorGetDebugMenuValue final : public SLdrFSMEditorData {
  rstl::string mMessage;
  uint mVariable;
  uint mDefaultVariable;

  SLdrFSMEditorGetDebugMenuValue();
  ~SLdrFSMEditorGetDebugMenuValue() override;

  static const SLdrFSMEditorGetDebugMenuValue* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorGetDebugMenuValue, 0x30);

SLdrFSMEditorGetDebugMenuValue* LoadFSMEditorGetDebugMenuValue(CInputStream& in, SLdrAllocator& allocator);
