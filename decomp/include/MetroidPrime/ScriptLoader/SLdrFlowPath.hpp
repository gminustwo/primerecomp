#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlowPathDebugData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlowPathEntryData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlowPathSideExitData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlowPathTransitionData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerSteeringStateData.hpp"

struct SLdrFlowPath final : SGOComponentProperties {
  CMayaSpline x8_;
  CMayaSpline x40_;
  CMayaSpline x78_;
  SLdrPlayerSteeringStateData mPlayerSteeringStateData;
  SLdrFlowPathEntryData mFlowPathEntryData;
  SLdrFlowPathTransitionData x100_;
  SLdrFlowPathTransitionData x110_;
  SLdrFlowPathSideExitData mFlowPathSideExitData;
  SLdrFlowPathDebugData mFlowPathDebugData;
  float x188_;
  float x18c_;
  float x190_;
  float x194_;
  float x198_;
  float x19c_;
  float x1a0_;
  float x1a4_;
  float x1a8_;
  float x1ac_;
  bool x1b0_;
  bool x1b1_;

  SLdrFlowPath();
  SLdrFlowPath(SLdrFlowPath&& other) = default;
  ~SLdrFlowPath() override;
  SLdrFlowPath& operator=(SLdrFlowPath&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFlowPath& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlowPath& from, SLdrFlowPath& to);
  static SLdrFlowPath MakeCopy(const SLdrFlowPath& from);
};
CHECK_SIZEOF(SLdrFlowPath, 0x1b8);
