#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathOffset.hpp"

class COrientationPathBehaviorData;

struct SLdrOrientationPathBehaviorData final : SLdrICameraBehaviorData {
  SLdrConvergence mConvergence;
  CMayaSpline mSpline;
  SLdrPathOffset mPathOffset;
  ELdrPathPositionMethod mPathPositionMethod;
  bool mUseSplineTime;
  bool mCutWhenFinished;
  bool mUseWaypointTransforms;

  SLdrOrientationPathBehaviorData();
  SLdrOrientationPathBehaviorData(SLdrOrientationPathBehaviorData&& other) = default;
  ~SLdrOrientationPathBehaviorData() override;
  SLdrOrientationPathBehaviorData& operator=(SLdrOrientationPathBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< COrientationPathBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrOrientationPathBehaviorData >& self) const;

  static void Load(SLdrOrientationPathBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOrientationPathBehaviorData& from, SLdrOrientationPathBehaviorData& to);
  static SLdrOrientationPathBehaviorData MakeCopy(const SLdrOrientationPathBehaviorData& from);
};
CHECK_SIZEOF(SLdrOrientationPathBehaviorData, 0xb8);
