#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPlayDirectAnim final : public SLdrFSMEditorData {
  int mAnim;
  float mRate;
  bool mLoop;

  SLdrFSMEditorPlayDirectAnim();
  ~SLdrFSMEditorPlayDirectAnim() override;

  static const SLdrFSMEditorPlayDirectAnim* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPlayDirectAnim, 0x18);

SLdrFSMEditorPlayDirectAnim* LoadFSMEditorPlayDirectAnim(CInputStream& in, SLdrAllocator& allocator);
