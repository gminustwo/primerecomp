#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorTriggerWithDataEnumValueReal32Data final : public SLdrFSMEditorData {
  CDataEnumValue xc_;
  float x10_;

  SLdrFSMEditorTriggerWithDataEnumValueReal32Data();
  ~SLdrFSMEditorTriggerWithDataEnumValueReal32Data() override;

  static const SLdrFSMEditorTriggerWithDataEnumValueReal32Data* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorTriggerWithDataEnumValueReal32Data, 0x18);

SLdrFSMEditorTriggerWithDataEnumValueReal32Data* LoadFSMEditorTriggerWithDataEnumValueReal32Data(CInputStream& in, SLdrAllocator& allocator);
