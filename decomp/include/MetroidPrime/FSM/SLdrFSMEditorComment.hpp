#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorComment final : public SLdrFSMEditorData {
  SLdrFSMEditorComment();
  ~SLdrFSMEditorComment() override;

  static const SLdrFSMEditorComment* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorComment, 0x10);

SLdrFSMEditorComment* LoadFSMEditorComment(CInputStream& in, SLdrAllocator& allocator);
