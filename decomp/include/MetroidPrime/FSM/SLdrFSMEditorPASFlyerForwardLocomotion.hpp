#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASFlyerForwardLocomotion final : public SLdrFSMEditorData {
  CFSMParameterData mIdle;
  CFSMParameterData mForward;
  CFSMParameterData mAscend;
  CFSMParameterData mDescend;
  float mMinSpeed;
  int mMirroring;
  bool mUseAlternatives;
  bool x135_;

  SLdrFSMEditorPASFlyerForwardLocomotion();
  ~SLdrFSMEditorPASFlyerForwardLocomotion() override;

  static const SLdrFSMEditorPASFlyerForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASFlyerForwardLocomotion, 0x138);

SLdrFSMEditorPASFlyerForwardLocomotion* LoadFSMEditorPASFlyerForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
