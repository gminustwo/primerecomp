// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_CameraBob_MP1Typedef.hpp"

SLdrTwk_CameraBob_MP1Typedef::SLdrTwk_CameraBob_MP1Typedef()
: mCameraBobExtentX(0.07f)
, mCameraBobExtentY(0.14f)
, mCameraBobPeriod(0.39f)
, mOrbitBobScale(0.77f)
, mMaxOrbitBobScale(0.8f)
, mSlowSpeedPeriodScale(0.3f)
, mTargetMagnitudeTrackingRate(0.1f)
, mLandingBobSpringConstant(1.5e+02f)
, mViewWanderRadius(0.1f)
, mViewWanderSpeedMin(0.1f)
, mViewWanderSpeedMax(0.4f)
, mViewWanderRollVariation(0.3f)
, mGunBobMagnitude(0.22f)
, mHelmetBobMagnitude(1.0f) {}

SLdrTwk_CameraBob_MP1Typedef::~SLdrTwk_CameraBob_MP1Typedef() {}

void SLdrTwk_CameraBob_MP1Typedef::Load(SLdrTwk_CameraBob_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xac62d9f9:
      to.mCameraBobExtentX = in.ReadReal32();
      break;
    case 0x31e509af:
      to.mCameraBobExtentY = in.ReadReal32();
      break;
    case 0xad40ceed:
      to.mCameraBobPeriod = in.ReadReal32();
      break;
    case 0x157faff3:
      to.mOrbitBobScale = in.ReadReal32();
      break;
    case 0xd042e173:
      to.mMaxOrbitBobScale = in.ReadReal32();
      break;
    case 0x34ab8d92:
      to.mSlowSpeedPeriodScale = in.ReadReal32();
      break;
    case 0x7fd85b83:
      to.mTargetMagnitudeTrackingRate = in.ReadReal32();
      break;
    case 0x2f75d322:
      to.mLandingBobSpringConstant = in.ReadReal32();
      break;
    case 0xcb2cd1cf:
      to.mViewWanderRadius = in.ReadReal32();
      break;
    case 0x1d075243:
      to.mViewWanderSpeedMin = in.ReadReal32();
      break;
    case 0x14854056:
      to.mViewWanderSpeedMax = in.ReadReal32();
      break;
    case 0x1ce5329b:
      to.mViewWanderRollVariation = in.ReadReal32();
      break;
    case 0x61cc8beb:
      to.mGunBobMagnitude = in.ReadReal32();
      break;
    case 0x0ca6297b:
      to.mHelmetBobMagnitude = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_CameraBob_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTwk_CameraBob_MP1Typedef::DeepCopyTo(const SLdrTwk_CameraBob_MP1Typedef& from, SLdrTwk_CameraBob_MP1Typedef& to) {
  to.mCameraBobExtentX = from.mCameraBobExtentX;
  to.mCameraBobExtentY = from.mCameraBobExtentY;
  to.mCameraBobPeriod = from.mCameraBobPeriod;
  to.mOrbitBobScale = from.mOrbitBobScale;
  to.mMaxOrbitBobScale = from.mMaxOrbitBobScale;
  to.mSlowSpeedPeriodScale = from.mSlowSpeedPeriodScale;
  to.mTargetMagnitudeTrackingRate = from.mTargetMagnitudeTrackingRate;
  to.mLandingBobSpringConstant = from.mLandingBobSpringConstant;
  to.mViewWanderRadius = from.mViewWanderRadius;
  to.mViewWanderSpeedMin = from.mViewWanderSpeedMin;
  to.mViewWanderSpeedMax = from.mViewWanderSpeedMax;
  to.mViewWanderRollVariation = from.mViewWanderRollVariation;
  to.mGunBobMagnitude = from.mGunBobMagnitude;
  to.mHelmetBobMagnitude = from.mHelmetBobMagnitude;
}

SLdrTwk_CameraBob_MP1Typedef SLdrTwk_CameraBob_MP1Typedef::MakeCopy(const SLdrTwk_CameraBob_MP1Typedef& from) {
  SLdrTwk_CameraBob_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
