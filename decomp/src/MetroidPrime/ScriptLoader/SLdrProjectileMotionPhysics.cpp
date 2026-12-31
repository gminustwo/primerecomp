// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionPhysics.hpp"

SLdrProjectileMotionPhysics::SLdrProjectileMotionPhysics()
: mLaunchVector(CVector3f(1.0f, 0.0f, 0.0f))
, mLocalLaunchVector(CVector3f(0.0f, 1.0f, 0.0f))
, mProjectileLaunchDirection(ELdrProjectileLaunchDirection(0))
, mProjectileLaunchDirectionSpace(ELdrProjectileLaunchDirectionSpace(0))
, mHorizontalSpread(1.8e+02f)
, mVerticalSpread(1.8e+02f)
, mMinSpeed(1e+01f)
, mMaxSpeed(1e+01f)
, mOriginatorVelocityOptions(ELdrOriginatorVelocityOptions(0))
, mLinkedObjectVelocityOptions(ELdrOriginatorVelocityOptions(0))
, mGravity(55.0f)
, mDepthBlendTime(0.3f)
, mLifetime(1.0f)
, mUseSpreadSplines(false)
, mUseSpeedSpline(false)
, mBlendToOriginatorDepth(false)
, mMirrorByCamera(false)
, mHasLifetime(false) {}

SLdrProjectileMotionPhysics::~SLdrProjectileMotionPhysics() {}

ETypedefInterfaceType SLdrProjectileMotionPhysics::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x20073581); }

void SLdrProjectileMotionPhysics::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProjectileMotionPhysics::Clone() const {
  rstl::ncrc_ptr< SLdrProjectileMotionPhysics > copy = rstl::make_ncrc_ptr< SLdrProjectileMotionPhysics >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProjectileMotionPhysics::Load(SLdrProjectileMotionPhysics& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbd091074:
      SLdrProjectileMotionCommonData::Load(to.mProjectileMotionCommonData, in, context);
      break;
    case 0x6134bdf7:
      to.mLaunchVector = CVector3f(in);
      break;
    case 0x513ab727:
      to.mLocalLaunchVector = CVector3f(in);
      break;
    case 0x73939c57:
      to.mHorizontalSpreadSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x55b58b65:
      to.mVerticalSpreadSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x36bb2d13:
      to.mSpeedSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x6cfcaa93:
      to.mProjectileLaunchDirection = LdrToEnum_ProjectileLaunchDirection(in);
      break;
    case 0x36288388:
      to.mProjectileLaunchDirectionSpace = LdrToEnum_ProjectileLaunchDirectionSpace(in);
      break;
    case 0xb83c3432:
      to.mHorizontalSpread = in.ReadReal32();
      break;
    case 0x9b24da44:
      to.mVerticalSpread = in.ReadReal32();
      break;
    case 0x0348d3a0:
      to.mMinSpeed = in.ReadReal32();
      break;
    case 0x1160b1f2:
      to.mMaxSpeed = in.ReadReal32();
      break;
    case 0xbb70337f:
      to.mOriginatorVelocityOptions = LdrToEnum_OriginatorVelocityOptions(in);
      break;
    case 0xb9f52185:
      to.mLinkedObjectVelocityOptions = LdrToEnum_OriginatorVelocityOptions(in);
      break;
    case 0x793c77ee:
      to.mGravity = in.ReadReal32();
      break;
    case 0xe4f59846:
      to.mDepthBlendTime = in.ReadReal32();
      break;
    case 0x717e8760:
      to.mLifetime = in.ReadReal32();
      break;
    case 0x173146a6:
      to.mUseSpreadSplines = in.ReadBool();
      break;
    case 0x9a370d25:
      to.mUseSpeedSpline = in.ReadBool();
      break;
    case 0xb77b5fc0:
      to.mBlendToOriginatorDepth = in.ReadBool();
      break;
    case 0x15096c1f:
      to.mMirrorByCamera = in.ReadBool();
      break;
    case 0xfc6d161b:
      to.mHasLifetime = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileMotionPhysics::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbd091074:
      size += SLdrProjectileMotionCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0x73939c57:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x55b58b65:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x36bb2d13:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileMotionPhysics::DeepCopyTo(const SLdrProjectileMotionPhysics& from, SLdrProjectileMotionPhysics& to) {
  SLdrProjectileMotionCommonData::DeepCopyTo(from.mProjectileMotionCommonData, to.mProjectileMotionCommonData);
  to.mLaunchVector = from.mLaunchVector;
  to.mLocalLaunchVector = from.mLocalLaunchVector;
  to.mHorizontalSpreadSpline = from.mHorizontalSpreadSpline;
  to.mVerticalSpreadSpline = from.mVerticalSpreadSpline;
  to.mSpeedSpline = from.mSpeedSpline;
  to.mProjectileLaunchDirection = from.mProjectileLaunchDirection;
  to.mProjectileLaunchDirectionSpace = from.mProjectileLaunchDirectionSpace;
  to.mHorizontalSpread = from.mHorizontalSpread;
  to.mVerticalSpread = from.mVerticalSpread;
  to.mMinSpeed = from.mMinSpeed;
  to.mMaxSpeed = from.mMaxSpeed;
  to.mOriginatorVelocityOptions = from.mOriginatorVelocityOptions;
  to.mLinkedObjectVelocityOptions = from.mLinkedObjectVelocityOptions;
  to.mGravity = from.mGravity;
  to.mDepthBlendTime = from.mDepthBlendTime;
  to.mLifetime = from.mLifetime;
  to.mUseSpreadSplines = from.mUseSpreadSplines;
  to.mUseSpeedSpline = from.mUseSpeedSpline;
  to.mBlendToOriginatorDepth = from.mBlendToOriginatorDepth;
  to.mMirrorByCamera = from.mMirrorByCamera;
  to.mHasLifetime = from.mHasLifetime;
}

SLdrProjectileMotionPhysics SLdrProjectileMotionPhysics::MakeCopy(const SLdrProjectileMotionPhysics& from) {
  SLdrProjectileMotionPhysics copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProjectileMotionPhysics);
