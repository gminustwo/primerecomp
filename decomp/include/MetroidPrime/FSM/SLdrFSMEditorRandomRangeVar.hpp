#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorRandomRangeVar final : public SLdrFSMEditorData {
  uint mVariable;
  uint mMinVariable;
  uint mMaxVariable;
  bool mWhole;

  SLdrFSMEditorRandomRangeVar();
  ~SLdrFSMEditorRandomRangeVar() override;

  static const SLdrFSMEditorRandomRangeVar* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorRandomRangeVar, 0x20);

SLdrFSMEditorRandomRangeVar* LoadFSMEditorRandomRangeVar(CInputStream& in, SLdrAllocator& allocator);
