#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorOneShot final : public SLdrFSMEditorData {
  int mAnim;
  bool mFaceDirection;
  bool x11_;
  int mMirroring;

  SLdrFSMEditorOneShot();
  ~SLdrFSMEditorOneShot() override;

  static const SLdrFSMEditorOneShot* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorOneShot, 0x18);

SLdrFSMEditorOneShot* LoadFSMEditorOneShot(CInputStream& in, SLdrAllocator& allocator);
