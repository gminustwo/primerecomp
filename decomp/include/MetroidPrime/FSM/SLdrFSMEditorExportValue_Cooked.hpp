#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorExportValue_Cooked final : public SLdrFSMEditorData {
  uint xc_;
  uint x10_;

  SLdrFSMEditorExportValue_Cooked();
  ~SLdrFSMEditorExportValue_Cooked() override;

  static const SLdrFSMEditorExportValue_Cooked* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorExportValue_Cooked, 0x18);

SLdrFSMEditorExportValue_Cooked* LoadFSMEditorExportValue_Cooked(CInputStream& in, SLdrAllocator& allocator);
