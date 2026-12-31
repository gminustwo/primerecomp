#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterEnum.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorMusicState final : public SLdrFSMEditorData {
  CFSMParameterEnum xc_;
  CFSMParameterEnum x14_;
  uint x1c_;
  uint x20_;

  SLdrFSMEditorMusicState();
  ~SLdrFSMEditorMusicState() override;

  static const SLdrFSMEditorMusicState* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorMusicState, 0x28);

SLdrFSMEditorMusicState* LoadFSMEditorMusicState(CInputStream& in, SLdrAllocator& allocator);
