#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CAdoptCameraStateBehaviorData;

struct SLdrAdoptCameraStateBehaviorData final : SLdrICameraBehaviorData {
  CVector3f mOffset;
  float mMinPitch;
  float mMaxPitch;
  bool mAdoptPosition;
  bool mLocalOffset;
  bool mAdoptOrientation;
  bool mLimitPitch;
  bool mAdoptFOV;
  bool mAdoptLookAt;
  bool mAdoptClipPlanes;

  SLdrAdoptCameraStateBehaviorData();
  SLdrAdoptCameraStateBehaviorData(SLdrAdoptCameraStateBehaviorData&& other) = default;
  ~SLdrAdoptCameraStateBehaviorData() override;
  SLdrAdoptCameraStateBehaviorData& operator=(SLdrAdoptCameraStateBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CAdoptCameraStateBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrAdoptCameraStateBehaviorData >& self) const;

  static void Load(SLdrAdoptCameraStateBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAdoptCameraStateBehaviorData& from, SLdrAdoptCameraStateBehaviorData& to);
  static SLdrAdoptCameraStateBehaviorData MakeCopy(const SLdrAdoptCameraStateBehaviorData& from);
};
CHECK_SIZEOF(SLdrAdoptCameraStateBehaviorData, 0x28);
