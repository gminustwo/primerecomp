#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLookAtOrientation.hpp"

class CCameraTargetOrientationBehaviorData;

struct SLdrCameraTargetOrientationBehaviorData final : SLdrICameraBehaviorData {
  SLdrLookAtOrientation mLookAtOrientation;
  CVector3f mOffset;
  bool mLocalOffset;
  bool mUseTargetUp;

  SLdrCameraTargetOrientationBehaviorData();
  SLdrCameraTargetOrientationBehaviorData(SLdrCameraTargetOrientationBehaviorData&& other) = default;
  ~SLdrCameraTargetOrientationBehaviorData() override;
  SLdrCameraTargetOrientationBehaviorData& operator=(SLdrCameraTargetOrientationBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CCameraTargetOrientationBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrCameraTargetOrientationBehaviorData >& self) const;

  static void Load(SLdrCameraTargetOrientationBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraTargetOrientationBehaviorData& from, SLdrCameraTargetOrientationBehaviorData& to);
  static SLdrCameraTargetOrientationBehaviorData MakeCopy(const SLdrCameraTargetOrientationBehaviorData& from);
};
CHECK_SIZEOF(SLdrCameraTargetOrientationBehaviorData, 0x20);
