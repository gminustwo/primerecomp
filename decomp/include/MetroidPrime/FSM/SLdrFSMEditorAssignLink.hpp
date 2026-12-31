#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorAssignLink final : public SLdrFSMEditorData {
  uint xc_;
  uint x10_;

  SLdrFSMEditorAssignLink();
  ~SLdrFSMEditorAssignLink() override;

  static const SLdrFSMEditorAssignLink* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorAssignLink, 0x18);

SLdrFSMEditorAssignLink* LoadFSMEditorAssignLink(CInputStream& in, SLdrAllocator& allocator);
