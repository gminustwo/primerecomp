#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorResetEventToDefault final : public SLdrFSMEditorData {
  uint xc_;

  SLdrFSMEditorResetEventToDefault();
  ~SLdrFSMEditorResetEventToDefault() override;

  static const SLdrFSMEditorResetEventToDefault* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorResetEventToDefault, 0x10);

SLdrFSMEditorResetEventToDefault* LoadFSMEditorResetEventToDefault(CInputStream& in, SLdrAllocator& allocator);
