#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorAssignEvent final : public SLdrFSMEditorData {
  uint xc_;
  uint x10_;

  SLdrFSMEditorAssignEvent();
  ~SLdrFSMEditorAssignEvent() override;

  static const SLdrFSMEditorAssignEvent* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorAssignEvent, 0x18);

SLdrFSMEditorAssignEvent* LoadFSMEditorAssignEvent(CInputStream& in, SLdrAllocator& allocator);
