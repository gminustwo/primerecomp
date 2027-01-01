#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorAutoVarRandomRange final : public SLdrFSMEditorData {
  uint mVariable;
  float mMin;
  float mMax;
  bool mWhole;

  SLdrFSMEditorAutoVarRandomRange();
  ~SLdrFSMEditorAutoVarRandomRange() override;

  static const SLdrFSMEditorAutoVarRandomRange* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorAutoVarRandomRange, 0x20);

SLdrFSMEditorAutoVarRandomRange* LoadFSMEditorAutoVarRandomRange(CInputStream& in, SLdrAllocator& allocator);
