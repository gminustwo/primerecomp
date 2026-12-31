#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorImportValue_Cooked final : public SLdrFSMEditorData {
  uint xc_;
  uint x10_;

  SLdrFSMEditorImportValue_Cooked();
  ~SLdrFSMEditorImportValue_Cooked() override;

  static const SLdrFSMEditorImportValue_Cooked* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorImportValue_Cooked, 0x18);

SLdrFSMEditorImportValue_Cooked* LoadFSMEditorImportValue_Cooked(CInputStream& in, SLdrAllocator& allocator);
