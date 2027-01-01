#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIProjectileMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionCommonData.hpp"

class CProjectileMotionTargetedSpline;

struct SLdrProjectileMotionTargetedSpline final : SLdrIProjectileMotion {
  SLdrProjectileMotionCommonData mProjectileMotionCommonData;
  CMayaSpline mProgressSpline;
  CMayaSpline mHeightSpline;
  ELdrProjectileSplineTargetType mProjectileSplineTargetType;
  float mPredictionTime;
  float mDuration;
  bool mOnlyActiveTargets;
  bool mAimAtCenter;

  SLdrProjectileMotionTargetedSpline();
  SLdrProjectileMotionTargetedSpline(SLdrProjectileMotionTargetedSpline&& other) = default;
  ~SLdrProjectileMotionTargetedSpline() override;
  SLdrProjectileMotionTargetedSpline& operator=(SLdrProjectileMotionTargetedSpline&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IProjectileMotion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIProjectileMotion >& self) const override;
  rstl::auto_ptr< CProjectileMotionTargetedSpline > BuildTypedef(const rstl::rc_ptr< SLdrProjectileMotionTargetedSpline >& self) const;

  static void Load(SLdrProjectileMotionTargetedSpline& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileMotionTargetedSpline& from, SLdrProjectileMotionTargetedSpline& to);
  static SLdrProjectileMotionTargetedSpline MakeCopy(const SLdrProjectileMotionTargetedSpline& from);
};
CHECK_SIZEOF(SLdrProjectileMotionTargetedSpline, 0x90);
