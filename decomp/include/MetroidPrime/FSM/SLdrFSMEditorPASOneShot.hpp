#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASOneShot final : public SLdrFSMEditorData {
  CFSMParameterData mParameters;
  bool mFaceDirection;
  bool x55_;
  int mMirroring;

  SLdrFSMEditorPASOneShot();
  ~SLdrFSMEditorPASOneShot() override;

  static const SLdrFSMEditorPASOneShot* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASOneShot, 0x60);

SLdrFSMEditorPASOneShot* LoadFSMEditorPASOneShot(CInputStream& in, SLdrAllocator& allocator);
