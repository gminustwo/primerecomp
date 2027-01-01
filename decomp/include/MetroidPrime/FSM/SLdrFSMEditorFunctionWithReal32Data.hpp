#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFunctionWithReal32Data final : public SLdrFSMEditorData {
  float xc_;

  SLdrFSMEditorFunctionWithReal32Data();
  ~SLdrFSMEditorFunctionWithReal32Data() override;

  static const SLdrFSMEditorFunctionWithReal32Data* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFunctionWithReal32Data, 0x10);

SLdrFSMEditorFunctionWithReal32Data* LoadFSMEditorFunctionWithReal32Data(CInputStream& in, SLdrAllocator& allocator);
