#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathOffset.hpp"

class CPathPositionBehaviorData;

struct SLdrPathPositionBehaviorData final : SLdrICameraBehaviorData {
  SLdrConvergence mConvergence;
  CMayaSpline mSpline;
  SLdrPathOffset mPathOffset;
  CMayaSpline mDistanceSpline;
  ELdrPathPositionMethod mPathPositionMethod;
  bool mUseSplineTime;
  bool mCutWhenFinished;
  bool mScaleOffsetByDistance;

  SLdrPathPositionBehaviorData();
  SLdrPathPositionBehaviorData(SLdrPathPositionBehaviorData&& other) = default;
  ~SLdrPathPositionBehaviorData() override;
  SLdrPathPositionBehaviorData& operator=(SLdrPathPositionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CPathPositionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrPathPositionBehaviorData >& self) const;

  static void Load(SLdrPathPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPathPositionBehaviorData& from, SLdrPathPositionBehaviorData& to);
  static SLdrPathPositionBehaviorData MakeCopy(const SLdrPathPositionBehaviorData& from);
};
CHECK_SIZEOF(SLdrPathPositionBehaviorData, 0xf0);
