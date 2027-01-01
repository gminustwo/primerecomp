#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorGetAnimationDuration final : public SLdrFSMEditorData {
  CFSMParameterData mParameters;
  float mWeight;
  uint mVariable;

  SLdrFSMEditorGetAnimationDuration();
  ~SLdrFSMEditorGetAnimationDuration() override;

  static const SLdrFSMEditorGetAnimationDuration* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorGetAnimationDuration, 0x60);

SLdrFSMEditorGetAnimationDuration* LoadFSMEditorGetAnimationDuration(CInputStream& in, SLdrAllocator& allocator);
