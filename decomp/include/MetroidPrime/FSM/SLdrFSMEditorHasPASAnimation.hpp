#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorHasPASAnimation final : public SLdrFSMEditorData {
  CFSMParameterData mParameters;
  float mWeight;

  SLdrFSMEditorHasPASAnimation();
  ~SLdrFSMEditorHasPASAnimation() override;

  static const SLdrFSMEditorHasPASAnimation* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorHasPASAnimation, 0x58);

SLdrFSMEditorHasPASAnimation* LoadFSMEditorHasPASAnimation(CInputStream& in, SLdrAllocator& allocator);
