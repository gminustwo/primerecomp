#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIProjectileMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionCommonData.hpp"

class CProjectileMotionPhysics;

struct SLdrProjectileMotionPhysics final : SLdrIProjectileMotion {
  SLdrProjectileMotionCommonData mProjectileMotionCommonData;
  CVector3f mLaunchVector;
  CVector3f mLocalLaunchVector;
  CMayaSpline mHorizontalSpreadSpline;
  CMayaSpline mVerticalSpreadSpline;
  CMayaSpline mSpeedSpline;
  ELdrProjectileLaunchDirection mProjectileLaunchDirection;
  ELdrProjectileLaunchDirectionSpace mProjectileLaunchDirectionSpace;
  float mHorizontalSpread;
  float mVerticalSpread;
  float mMinSpeed;
  float mMaxSpeed;
  ELdrOriginatorVelocityOptions mOriginatorVelocityOptions;
  ELdrOriginatorVelocityOptions mLinkedObjectVelocityOptions;
  float mGravity;
  float mDepthBlendTime;
  float mLifetime;
  bool mUseSpreadSplines;
  bool mUseSpeedSpline;
  bool mBlendToOriginatorDepth;
  bool mMirrorByCamera;
  bool mHasLifetime;

  SLdrProjectileMotionPhysics();
  SLdrProjectileMotionPhysics(SLdrProjectileMotionPhysics&& other) = default;
  ~SLdrProjectileMotionPhysics() override;
  SLdrProjectileMotionPhysics& operator=(SLdrProjectileMotionPhysics&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IProjectileMotion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIProjectileMotion >& self) const override;
  rstl::auto_ptr< CProjectileMotionPhysics > BuildTypedef(const rstl::rc_ptr< SLdrProjectileMotionPhysics >& self) const;

  static void Load(SLdrProjectileMotionPhysics& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileMotionPhysics& from, SLdrProjectileMotionPhysics& to);
  static SLdrProjectileMotionPhysics MakeCopy(const SLdrProjectileMotionPhysics& from);
};
CHECK_SIZEOF(SLdrProjectileMotionPhysics, 0x108);
