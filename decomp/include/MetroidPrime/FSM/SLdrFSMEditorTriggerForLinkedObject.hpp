#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorTriggerForLinkedObject final : public SLdrFSMEditorData {
  uint xc_;

  SLdrFSMEditorTriggerForLinkedObject();
  ~SLdrFSMEditorTriggerForLinkedObject() override;

  static const SLdrFSMEditorTriggerForLinkedObject* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorTriggerForLinkedObject, 0x10);

SLdrFSMEditorTriggerForLinkedObject* LoadFSMEditorTriggerForLinkedObject(CInputStream& in, SLdrAllocator& allocator);
