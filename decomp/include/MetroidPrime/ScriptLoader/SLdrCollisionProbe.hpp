#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCollisionProbe final : SGOComponentProperties {
  CVector3f mDirection;
  rstl::rc_ptr< STypedefInterfaceProperties > x18_;
  float mLength;
  float mTargetExtraLength;
  float mStartOffset;
  float mRadius;
  ELdrMaterialTypeEnum mMaterialTypeEnum;
  float mHitOffset;
  ELdrCollisionProbeOrientation mCollisionProbeOrientation;
  float mMinTargetDistance;
  float mMaxTargetDistance;
  float mMaxYaw;
  float mMaxPitch;
  float mPeriod;
  bool mExcludeMaterial;
  bool mCheckTargetDistance;
  bool mCheckYaw;
  bool mCheckPitch;

  SLdrCollisionProbe();
  SLdrCollisionProbe(SLdrCollisionProbe&& other) = default;
  ~SLdrCollisionProbe() override;
  SLdrCollisionProbe& operator=(SLdrCollisionProbe&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCollisionProbe& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionProbe& from, SLdrCollisionProbe& to);
  static SLdrCollisionProbe MakeCopy(const SLdrCollisionProbe& from);
};
CHECK_SIZEOF(SLdrCollisionProbe, 0x60);
