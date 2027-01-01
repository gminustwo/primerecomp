#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPlayAnim final : public SLdrFSMEditorData {
  CFSMParameterData mParameters;
  float mRate;
  bool mLoop;

  SLdrFSMEditorPlayAnim();
  ~SLdrFSMEditorPlayAnim() override;

  static const SLdrFSMEditorPlayAnim* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPlayAnim, 0x60);

SLdrFSMEditorPlayAnim* LoadFSMEditorPlayAnim(CInputStream& in, SLdrAllocator& allocator);
