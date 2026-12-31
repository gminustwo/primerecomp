#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASLooping final : public SLdrFSMEditorData {
  CFSMParameterData mParameters;
  bool mFaceDirection;
  bool x55_;
  int mMirroring;

  SLdrFSMEditorPASLooping();
  ~SLdrFSMEditorPASLooping() override;

  static const SLdrFSMEditorPASLooping* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASLooping, 0x60);

SLdrFSMEditorPASLooping* LoadFSMEditorPASLooping(CInputStream& in, SLdrAllocator& allocator);
