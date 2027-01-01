#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CFirstPersonAimBehaviorData;

struct SLdrFirstPersonAimBehaviorData final : SLdrICameraBehaviorData {
  CMayaSpline mStickSpline;
  CMayaSpline mYawBoostSpline;
  CMayaSpline mPitchBoostSpline;
  CMayaSpline xb0_;
  CMayaSpline xe8_;
  CMayaSpline x120_;
  CMayaSpline x158_;
  float mYawSpeed;
  float mPitchSpeed;
  float mMaxBoostAngle;
  float mMinPitch;
  float mMaxPitch;
  float mInitialPitch;
  bool mUseBoost;
  bool mResetPitch;
  bool x1aa_;
  bool x1ab_;
  bool x1ac_;
  bool x1ad_;
  bool mIgnoreHeldPitch;

  SLdrFirstPersonAimBehaviorData();
  SLdrFirstPersonAimBehaviorData(SLdrFirstPersonAimBehaviorData&& other) = default;
  ~SLdrFirstPersonAimBehaviorData() override;
  SLdrFirstPersonAimBehaviorData& operator=(SLdrFirstPersonAimBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CFirstPersonAimBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrFirstPersonAimBehaviorData >& self) const;

  static void Load(SLdrFirstPersonAimBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFirstPersonAimBehaviorData& from, SLdrFirstPersonAimBehaviorData& to);
  static SLdrFirstPersonAimBehaviorData MakeCopy(const SLdrFirstPersonAimBehaviorData& from);
};
CHECK_SIZEOF(SLdrFirstPersonAimBehaviorData, 0x1b0);
