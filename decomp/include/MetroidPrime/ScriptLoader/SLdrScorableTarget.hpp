#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScorableTarget final : SGOComponentProperties {
  CDataEnumValue mScorableType;
  float mScoreMultiplier;
  float mScoreBonus;
  float mPhysicalRadius;
  float mTargetableRadiusMin;
  float mTargetableRadiusMax;
  float mViewerMaxLateralAngle;
  float mViewerMaxVerticalAngle;
  float mTargetMaxLateralAngle;
  float mTargetMaxVerticalAngle;
  float mMaxAngleToSwitch;
  bool mCheckLineOfSight;
  bool x35_;
  bool mActive;

  SLdrScorableTarget();
  SLdrScorableTarget(SLdrScorableTarget&& other) = default;
  ~SLdrScorableTarget() override;
  SLdrScorableTarget& operator=(SLdrScorableTarget&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrScorableTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScorableTarget& from, SLdrScorableTarget& to);
  static SLdrScorableTarget MakeCopy(const SLdrScorableTarget& from);
};
CHECK_SIZEOF(SLdrScorableTarget, 0x38);
