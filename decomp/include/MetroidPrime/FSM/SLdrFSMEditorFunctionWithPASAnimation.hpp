#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFunctionWithPASAnimation final : public SLdrFSMEditorData {
  CFSMParameterData mParameters;
  float x54_;

  SLdrFSMEditorFunctionWithPASAnimation();
  ~SLdrFSMEditorFunctionWithPASAnimation() override;

  static const SLdrFSMEditorFunctionWithPASAnimation* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFunctionWithPASAnimation, 0x58);

SLdrFSMEditorFunctionWithPASAnimation* LoadFSMEditorFunctionWithPASAnimation(CInputStream& in, SLdrAllocator& allocator);
