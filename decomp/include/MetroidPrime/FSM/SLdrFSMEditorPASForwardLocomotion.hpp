#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASForwardLocomotion final : public SLdrFSMEditorData {
  CFSMParameterData mIdle;
  CFSMParameterData mForward;
  float mMinSpeed;
  int mMirroring;
  bool mUseAlternatives;
  bool mNeverLoop;

  SLdrFSMEditorPASForwardLocomotion();
  ~SLdrFSMEditorPASForwardLocomotion() override;

  static const SLdrFSMEditorPASForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASForwardLocomotion, 0xa8);

SLdrFSMEditorPASForwardLocomotion* LoadFSMEditorPASForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
