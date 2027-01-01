#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CSurfacePositionBehaviorData;

struct SLdrSurfacePositionBehaviorData final : SLdrICameraBehaviorData {
  SLdrConvergence mConvergence;
  CMayaSpline mOffsetX;
  CMayaSpline mOffsetY;
  CMayaSpline mOffsetZ;
  CMayaSpline mSurfaceOffsetX;
  CMayaSpline mSurfaceOffsetY;
  ELdrLookAtType mLookAtType;
  bool mUseTargetSpace;

  SLdrSurfacePositionBehaviorData();
  SLdrSurfacePositionBehaviorData(SLdrSurfacePositionBehaviorData&& other) = default;
  ~SLdrSurfacePositionBehaviorData() override;
  SLdrSurfacePositionBehaviorData& operator=(SLdrSurfacePositionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CSurfacePositionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrSurfacePositionBehaviorData >& self) const;

  static void Load(SLdrSurfacePositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSurfacePositionBehaviorData& from, SLdrSurfacePositionBehaviorData& to);
  static SLdrSurfacePositionBehaviorData MakeCopy(const SLdrSurfacePositionBehaviorData& from);
};
CHECK_SIZEOF(SLdrSurfacePositionBehaviorData, 0x158);
