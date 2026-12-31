#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorFlyerForwardLocomotion final : public SLdrFSMEditorData {
  int mIdle;
  int mForward;
  int mAscend;
  int mDescend;
  float mMinSpeed;
  int mMirroring;
  bool mUseAlternatives;
  bool x25_;

  SLdrFSMEditorFlyerForwardLocomotion();
  ~SLdrFSMEditorFlyerForwardLocomotion() override;

  static const SLdrFSMEditorFlyerForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorFlyerForwardLocomotion, 0x28);

SLdrFSMEditorFlyerForwardLocomotion* LoadFSMEditorFlyerForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
