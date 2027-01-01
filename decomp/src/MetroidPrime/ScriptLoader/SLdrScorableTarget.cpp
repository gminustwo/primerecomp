// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScorableTarget.hpp"

SLdrScorableTarget::SLdrScorableTarget()
: mScorableType(CDataEnumValue::Invalid())
, mScoreMultiplier(1.0f)
, mScoreBonus(0.0f)
, mPhysicalRadius(0.5f)
, mTargetableRadiusMin(0.0f)
, mTargetableRadiusMax(6e+01f)
, mViewerMaxLateralAngle(2e+01f)
, mViewerMaxVerticalAngle(15.0f)
, mTargetMaxLateralAngle(-1.0f)
, mTargetMaxVerticalAngle(-1.0f)
, mMaxAngleToSwitch(6e+01f)
, mCheckLineOfSight(true)
, x35_(false)
, mActive(true) {}

SLdrScorableTarget::~SLdrScorableTarget() {}

void SLdrScorableTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrScorableTarget::Load(SLdrScorableTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x282927f9:
      to.mScorableType = CDataEnumValue(in);
      break;
    case 0x0f6bbc6a:
      to.mScoreMultiplier = in.ReadReal32();
      break;
    case 0xa091779f:
      to.mScoreBonus = in.ReadReal32();
      break;
    case 0xcc8766a2:
      to.mPhysicalRadius = in.ReadReal32();
      break;
    case 0x358b3cc6:
      to.mTargetableRadiusMin = in.ReadReal32();
      break;
    case 0xa5d4fcfd:
      to.mTargetableRadiusMax = in.ReadReal32();
      break;
    case 0xa5c0e299:
      to.mViewerMaxLateralAngle = in.ReadReal32();
      break;
    case 0x6051fd20:
      to.mViewerMaxVerticalAngle = in.ReadReal32();
      break;
    case 0xf24dbb7b:
      to.mTargetMaxLateralAngle = in.ReadReal32();
      break;
    case 0x7d2d8884:
      to.mTargetMaxVerticalAngle = in.ReadReal32();
      break;
    case 0x56fb4afa:
      to.mMaxAngleToSwitch = in.ReadReal32();
      break;
    case 0xa339b2d6:
      to.mCheckLineOfSight = in.ReadBool();
      break;
    case 0x7f0206ce:
      to.x35_ = in.ReadBool();
      break;
    case 0x957dfe5b:
      to.mActive = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScorableTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScorableTarget::DeepCopyTo(const SLdrScorableTarget& from, SLdrScorableTarget& to) {
  to.mScorableType = from.mScorableType;
  to.mScoreMultiplier = from.mScoreMultiplier;
  to.mScoreBonus = from.mScoreBonus;
  to.mPhysicalRadius = from.mPhysicalRadius;
  to.mTargetableRadiusMin = from.mTargetableRadiusMin;
  to.mTargetableRadiusMax = from.mTargetableRadiusMax;
  to.mViewerMaxLateralAngle = from.mViewerMaxLateralAngle;
  to.mViewerMaxVerticalAngle = from.mViewerMaxVerticalAngle;
  to.mTargetMaxLateralAngle = from.mTargetMaxLateralAngle;
  to.mTargetMaxVerticalAngle = from.mTargetMaxVerticalAngle;
  to.mMaxAngleToSwitch = from.mMaxAngleToSwitch;
  to.mCheckLineOfSight = from.mCheckLineOfSight;
  to.x35_ = from.x35_;
  to.mActive = from.mActive;
}

SLdrScorableTarget SLdrScorableTarget::MakeCopy(const SLdrScorableTarget& from) {
  SLdrScorableTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrScorableTarget);
