#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorDistFromPlayer final : public SLdrFSMEditorData {
  uint xc_;
  uint x10_;
  bool x14_;

  SLdrFSMEditorDistFromPlayer();
  ~SLdrFSMEditorDistFromPlayer() override;

  static const SLdrFSMEditorDistFromPlayer* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorDistFromPlayer, 0x18);

SLdrFSMEditorDistFromPlayer* LoadFSMEditorDistFromPlayer(CInputStream& in, SLdrAllocator& allocator);
