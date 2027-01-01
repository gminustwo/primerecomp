#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorStopAnim final : public SLdrFSMEditorData {
  CFSMParameterData mParameters;

  SLdrFSMEditorStopAnim();
  ~SLdrFSMEditorStopAnim() override;

  static const SLdrFSMEditorStopAnim* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorStopAnim, 0x58);

SLdrFSMEditorStopAnim* LoadFSMEditorStopAnim(CInputStream& in, SLdrAllocator& allocator);
