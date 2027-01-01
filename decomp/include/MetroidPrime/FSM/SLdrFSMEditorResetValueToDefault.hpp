#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorResetValueToDefault final : public SLdrFSMEditorData {
  uint xc_;

  SLdrFSMEditorResetValueToDefault();
  ~SLdrFSMEditorResetValueToDefault() override;

  static const SLdrFSMEditorResetValueToDefault* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorResetValueToDefault, 0x10);

SLdrFSMEditorResetValueToDefault* LoadFSMEditorResetValueToDefault(CInputStream& in, SLdrAllocator& allocator);
