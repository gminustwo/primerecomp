#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorStopDirectAnim final : public SLdrFSMEditorData {
  int mAnim;

  SLdrFSMEditorStopDirectAnim();
  ~SLdrFSMEditorStopDirectAnim() override;

  static const SLdrFSMEditorStopDirectAnim* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorStopDirectAnim, 0x10);

SLdrFSMEditorStopDirectAnim* LoadFSMEditorStopDirectAnim(CInputStream& in, SLdrAllocator& allocator);
