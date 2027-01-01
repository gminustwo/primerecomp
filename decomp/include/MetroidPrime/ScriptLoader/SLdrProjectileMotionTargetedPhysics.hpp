#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIProjectileMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileConstraints.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionCommonData.hpp"

class CProjectileMotionTargetedPhysics;

struct SLdrProjectileMotionTargetedPhysics final : SLdrIProjectileMotion {
  SLdrProjectileMotionCommonData mProjectileMotionCommonData;
  CDataEnumBitField x10_;
  rstl::rc_ptr< STypedefInterfaceProperties > mAimTargeting;
  SLdrProjectileConstraints mProjectileConstraints;
  CVector3f xa0_;
  SLdrCollisionFilters mCollisionFilters;
  ELdrProjectilePhysicsTargetType mProjectilePhysicsTargetType;
  float mPredictionTime;
  ELdrProjectilePhysicsTargetCalculatedValue mProjectilePhysicsTargetCalculatedValue;
  float xd0_;
  float xd4_;
  float xd8_;
  float xdc_;
  float xe0_;
  float mMultiShotSpacing;
  float mMinHorizontalDistance;
  float mMaxHorizontalDistance;
  float mMinVerticalDistance;
  float mMaxVerticalDistance;
  float mMinDistance;
  float mMaxDistance;
  float x100_;
  float x104_;
  bool mUseOriginatorInaccuracy;
  bool mSpreadMultiShot;
  bool mOnlyActiveTargets;
  bool mLimitHorizontalDistance;
  bool mLimitVerticalDistance;
  bool mStopAtTargetDepth;
  bool mIgnoreDepth;
  bool mLimitDistance;
  bool x110_;
  bool x111_;
  bool x112_;

  SLdrProjectileMotionTargetedPhysics();
  SLdrProjectileMotionTargetedPhysics(SLdrProjectileMotionTargetedPhysics&& other) = default;
  ~SLdrProjectileMotionTargetedPhysics() override;
  SLdrProjectileMotionTargetedPhysics& operator=(SLdrProjectileMotionTargetedPhysics&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IProjectileMotion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIProjectileMotion >& self) const override;
  rstl::auto_ptr< CProjectileMotionTargetedPhysics > BuildTypedef(const rstl::rc_ptr< SLdrProjectileMotionTargetedPhysics >& self) const;

  static void Load(SLdrProjectileMotionTargetedPhysics& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileMotionTargetedPhysics& from, SLdrProjectileMotionTargetedPhysics& to);
  static SLdrProjectileMotionTargetedPhysics MakeCopy(const SLdrProjectileMotionTargetedPhysics& from);
};
CHECK_SIZEOF(SLdrProjectileMotionTargetedPhysics, 0x118);
