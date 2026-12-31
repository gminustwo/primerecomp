// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSnakeWeedSwarmMP1.hpp"

SLdrSnakeWeedSwarmMP1::SLdrSnakeWeedSwarmMP1()
: mSfxId1(CObjectId::Invalid())
, mSfxId2(CObjectId::Invalid())
, mSfxId3(CObjectId::Invalid())
, x188_(0.3f)
, mSpacing(1.0f)
, mHeight(1.0f)
, mVariance(0.5f)
, mWeaponDamageRadius(4.0f)
, mMaxPlayerDistance(1.0f)
, mLoweredTime(2.0f)
, mLoweredTimeVariation(0.2f)
, mMaxDepth(2.5f)
, mSpeed(1.5f)
, mSpeedVariation(3.0f)
, mSlopeAngle(5.0f)
, mScaleMin(1.0f)
, mScaleMax(1.0f)
, mDistanceBelowGround(0.0f)
, x1c4_(0.0f) {}

SLdrSnakeWeedSwarmMP1::~SLdrSnakeWeedSwarmMP1() {}

void SLdrSnakeWeedSwarmMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSnakeWeedSwarmMP1::Load(SLdrSnakeWeedSwarmMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcbaaf9ab:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0x1c7257aa:
      to.mSfxId1 = CObjectId(in);
      break;
    case 0x689be3e2:
      to.mSfxId2 = CObjectId(in);
      break;
    case 0x75896b4d:
      to.mSfxId3 = CObjectId(in);
      break;
    case 0x84770c30:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xdcfa2d2e:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0x6cc70b55:
      to.x188_ = in.ReadReal32();
      break;
    case 0x89ffca06:
      to.mSpacing = in.ReadReal32();
      break;
    case 0x488ba8b3:
      to.mHeight = in.ReadReal32();
      break;
    case 0xba567d81:
      to.mVariance = in.ReadReal32();
      break;
    case 0x0a69b92c:
      to.mWeaponDamageRadius = in.ReadReal32();
      break;
    case 0x6c7d99aa:
      to.mMaxPlayerDistance = in.ReadReal32();
      break;
    case 0x7a87a1a0:
      to.mLoweredTime = in.ReadReal32();
      break;
    case 0xe6841d40:
      to.mLoweredTimeVariation = in.ReadReal32();
      break;
    case 0x6eb9a804:
      to.mMaxDepth = in.ReadReal32();
      break;
    case 0x03d508fd:
      to.mSpeed = in.ReadReal32();
      break;
    case 0x665baccf:
      to.mSpeedVariation = in.ReadReal32();
      break;
    case 0xe4f1cec3:
      to.mSlopeAngle = in.ReadReal32();
      break;
    case 0x91dd91a9:
      to.mScaleMin = in.ReadReal32();
      break;
    case 0xcac695fc:
      to.mScaleMax = in.ReadReal32();
      break;
    case 0xd7968bcf:
      to.mDistanceBelowGround = in.ReadReal32();
      break;
    case 0x70e4bfc8:
      to.x1c4_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSnakeWeedSwarmMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcbaaf9ab:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x84770c30:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xdcfa2d2e:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSnakeWeedSwarmMP1::DeepCopyTo(const SLdrSnakeWeedSwarmMP1& from, SLdrSnakeWeedSwarmMP1& to) {
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  to.mSfxId1 = from.mSfxId1;
  to.mSfxId2 = from.mSfxId2;
  to.mSfxId3 = from.mSfxId3;
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  to.x188_ = from.x188_;
  to.mSpacing = from.mSpacing;
  to.mHeight = from.mHeight;
  to.mVariance = from.mVariance;
  to.mWeaponDamageRadius = from.mWeaponDamageRadius;
  to.mMaxPlayerDistance = from.mMaxPlayerDistance;
  to.mLoweredTime = from.mLoweredTime;
  to.mLoweredTimeVariation = from.mLoweredTimeVariation;
  to.mMaxDepth = from.mMaxDepth;
  to.mSpeed = from.mSpeed;
  to.mSpeedVariation = from.mSpeedVariation;
  to.mSlopeAngle = from.mSlopeAngle;
  to.mScaleMin = from.mScaleMin;
  to.mScaleMax = from.mScaleMax;
  to.mDistanceBelowGround = from.mDistanceBelowGround;
  to.x1c4_ = from.x1c4_;
}

SLdrSnakeWeedSwarmMP1 SLdrSnakeWeedSwarmMP1::MakeCopy(const SLdrSnakeWeedSwarmMP1& from) {
  SLdrSnakeWeedSwarmMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSnakeWeedSwarmMP1);
