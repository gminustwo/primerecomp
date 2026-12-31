#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFunctionForLinkedObject final : public SLdrFSMEditorData {
  uint xc_;

  SLdrFSMEditorFunctionForLinkedObject();
  ~SLdrFSMEditorFunctionForLinkedObject() override;

  static const SLdrFSMEditorFunctionForLinkedObject* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFunctionForLinkedObject, 0x10);

SLdrFSMEditorFunctionForLinkedObject* LoadFSMEditorFunctionForLinkedObject(CInputStream& in, SLdrAllocator& allocator);
