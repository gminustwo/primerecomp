#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorUpdateGridXY final : public SLdrFSMEditorData {
  CFSMParameterData mParameters;
  float mWeight;
  uint mVariableX;
  uint mVariableY;

  SLdrFSMEditorUpdateGridXY();
  ~SLdrFSMEditorUpdateGridXY() override;

  static const SLdrFSMEditorUpdateGridXY* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorUpdateGridXY, 0x60);

SLdrFSMEditorUpdateGridXY* LoadFSMEditorUpdateGridXY(CInputStream& in, SLdrAllocator& allocator);
