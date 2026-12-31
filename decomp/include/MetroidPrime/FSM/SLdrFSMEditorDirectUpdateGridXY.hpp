#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorDirectUpdateGridXY final : public SLdrFSMEditorData {
  int mAnim;
  uint mVariableX;
  uint mVariableY;

  SLdrFSMEditorDirectUpdateGridXY();
  ~SLdrFSMEditorDirectUpdateGridXY() override;

  static const SLdrFSMEditorDirectUpdateGridXY* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorDirectUpdateGridXY, 0x18);

SLdrFSMEditorDirectUpdateGridXY* LoadFSMEditorDirectUpdateGridXY(CInputStream& in, SLdrAllocator& allocator);
