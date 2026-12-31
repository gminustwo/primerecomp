#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CSurfaceInputBehaviorData;

struct SLdrSurfaceInputBehaviorData final : SLdrICameraBehaviorData {
  rstl::rc_ptr< STypedefInterfaceProperties > mHorizontalInput;
  CMayaSpline mHorizontalSpline;
  rstl::rc_ptr< STypedefInterfaceProperties > mVerticalInput;
  CMayaSpline mVerticalSpline;
  ELdrSurfaceInputBehaviorType mSurfaceInputBehaviorType;

  SLdrSurfaceInputBehaviorData();
  SLdrSurfaceInputBehaviorData(SLdrSurfaceInputBehaviorData&& other) = default;
  ~SLdrSurfaceInputBehaviorData() override;
  SLdrSurfaceInputBehaviorData& operator=(SLdrSurfaceInputBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CSurfaceInputBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrSurfaceInputBehaviorData >& self) const;

  static void Load(SLdrSurfaceInputBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSurfaceInputBehaviorData& from, SLdrSurfaceInputBehaviorData& to);
  static SLdrSurfaceInputBehaviorData MakeCopy(const SLdrSurfaceInputBehaviorData& from);
};
CHECK_SIZEOF(SLdrSurfaceInputBehaviorData, 0xa0);
