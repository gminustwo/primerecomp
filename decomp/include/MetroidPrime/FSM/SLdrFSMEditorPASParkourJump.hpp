#pragma once

// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/CFSMParameterData.hpp"
#include "MetroidPrime/FSM/CFSMProperties.hpp"

struct SLdrFSMEditorPASParkourJump final : public SLdrFSMEditorData {
  CFSMParameterData mGroundLaunch;
  CFSMParameterData mGroundToWallArc;
  CFSMParameterData mGroundToWallLoop;
  CFSMParameterData mWallLand;
  CFSMParameterData mWallLaunch;
  CFSMParameterData mWallToGroundArc;
  CFSMParameterData mWallToGroundLoop;
  CFSMParameterData mGroundLand;
  CFSMParameterData mWallToWallArc;
  CFSMParameterData mWallToWallLoop;
  CFSMParameterData mWallToWallInitialLaunch;
  CFSMParameterData mWallToWallRepeatLaunch;
  CFSMParameterData mWallToWallLand;

  SLdrFSMEditorPASParkourJump();
  ~SLdrFSMEditorPASParkourJump() override;

  static const SLdrFSMEditorPASParkourJump* GetProperties(const CFSMProperties& properties);
};
CHECK_SIZEOF(SLdrFSMEditorPASParkourJump, 0x3b8);

SLdrFSMEditorPASParkourJump* LoadFSMEditorPASParkourJump(CInputStream& in, SLdrAllocator& allocator);
