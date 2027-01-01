#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorResetLinkToDefault final : public SLdrFSMEditorData {
  uint xc_;

  SLdrFSMEditorResetLinkToDefault();
  ~SLdrFSMEditorResetLinkToDefault() override;

  static const SLdrFSMEditorResetLinkToDefault* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorResetLinkToDefault, 0x10);

SLdrFSMEditorResetLinkToDefault* LoadFSMEditorResetLinkToDefault(CInputStream& in, SLdrAllocator& allocator);
