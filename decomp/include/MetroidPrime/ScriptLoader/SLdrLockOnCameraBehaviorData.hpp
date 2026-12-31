#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CLockOnCameraBehaviorData;

struct SLdrLockOnCameraBehaviorData final : SLdrICameraBehaviorData {
  float mDistance;
  float mSideOffset;
  float mHeightOffset;
  float mYaw;
  float mMinPitch;
  float mPitch;
  float mMaxPitch;
  float mMinScreenHeight;
  float mMaxScreenHeight;

  SLdrLockOnCameraBehaviorData();
  SLdrLockOnCameraBehaviorData(SLdrLockOnCameraBehaviorData&& other) = default;
  ~SLdrLockOnCameraBehaviorData() override;
  SLdrLockOnCameraBehaviorData& operator=(SLdrLockOnCameraBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CLockOnCameraBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrLockOnCameraBehaviorData >& self) const;

  static void Load(SLdrLockOnCameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLockOnCameraBehaviorData& from, SLdrLockOnCameraBehaviorData& to);
  static SLdrLockOnCameraBehaviorData MakeCopy(const SLdrLockOnCameraBehaviorData& from);
};
CHECK_SIZEOF(SLdrLockOnCameraBehaviorData, 0x30);
