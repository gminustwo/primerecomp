#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorIsAnimActive final : public SLdrFSMEditorData {
  CFSMParameterData mParameters;
  float mWeight;

  SLdrFSMEditorIsAnimActive();
  ~SLdrFSMEditorIsAnimActive() override;

  static const SLdrFSMEditorIsAnimActive* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorIsAnimActive, 0x58);

SLdrFSMEditorIsAnimActive* LoadFSMEditorIsAnimActive(CInputStream& in, SLdrAllocator& allocator);
