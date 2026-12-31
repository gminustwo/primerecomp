#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFunctionWithSlavePASAnimation final : public SLdrFSMEditorData {
  CFSMParameterData mParameters;
  float x54_;

  SLdrFSMEditorFunctionWithSlavePASAnimation();
  ~SLdrFSMEditorFunctionWithSlavePASAnimation() override;

  static const SLdrFSMEditorFunctionWithSlavePASAnimation* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFunctionWithSlavePASAnimation, 0x58);

SLdrFSMEditorFunctionWithSlavePASAnimation* LoadFSMEditorFunctionWithSlavePASAnimation(CInputStream& in, SLdrAllocator& allocator);
