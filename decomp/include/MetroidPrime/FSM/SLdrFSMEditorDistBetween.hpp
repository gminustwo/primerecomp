#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorDistBetween final : public SLdrFSMEditorData {
  uint xc_;
  uint x10_;
  uint x14_;
  bool x18_;

  SLdrFSMEditorDistBetween();
  ~SLdrFSMEditorDistBetween() override;

  static const SLdrFSMEditorDistBetween* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorDistBetween, 0x20);

SLdrFSMEditorDistBetween* LoadFSMEditorDistBetween(CInputStream& in, SLdrAllocator& allocator);
