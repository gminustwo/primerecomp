#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorStateDelay final : public SLdrFSMEditorData {
  float mDelay;

  SLdrFSMEditorStateDelay();
  ~SLdrFSMEditorStateDelay() override;

  static const SLdrFSMEditorStateDelay* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorStateDelay, 0x10);

SLdrFSMEditorStateDelay* LoadFSMEditorStateDelay(CInputStream& in, SLdrAllocator& allocator);
