#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorForwardLocomotion final : public SLdrFSMEditorData {
  int mIdle;
  int mForward;
  float mMinSpeed;
  int mMirroring;
  bool mUseAlternatives;
  bool mNeverLoop;

  SLdrFSMEditorForwardLocomotion();
  ~SLdrFSMEditorForwardLocomotion() override;

  static const SLdrFSMEditorForwardLocomotion* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorForwardLocomotion, 0x20);

SLdrFSMEditorForwardLocomotion* LoadFSMEditorForwardLocomotion(CInputStream& in, SLdrAllocator& allocator);
