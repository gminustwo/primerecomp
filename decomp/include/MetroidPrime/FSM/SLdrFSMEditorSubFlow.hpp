#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorSubFlow final : public SLdrFSMEditorData {
  CObjectId mObjectId;

  SLdrFSMEditorSubFlow();
  ~SLdrFSMEditorSubFlow() override;

  static const SLdrFSMEditorSubFlow* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorSubFlow, 0x20);

SLdrFSMEditorSubFlow* LoadFSMEditorSubFlow(CInputStream& in, SLdrAllocator& allocator);
