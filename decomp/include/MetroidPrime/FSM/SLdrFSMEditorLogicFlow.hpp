#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorLogicFlow final : public SLdrFSMEditorData {
  CObjectId mObjectId;

  SLdrFSMEditorLogicFlow();
  ~SLdrFSMEditorLogicFlow() override;

  static const SLdrFSMEditorLogicFlow* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorLogicFlow, 0x20);

SLdrFSMEditorLogicFlow* LoadFSMEditorLogicFlow(CInputStream& in, SLdrAllocator& allocator);
