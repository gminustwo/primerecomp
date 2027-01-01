// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickupMP1.hpp"

SLdrPickupMP1::SLdrPickupMP1()
: mModel(CObjectId::Invalid())
, mPickupEffect(CObjectId::Invalid())
, mItemType(0)
, mCapacity(1)
, mAmount(1)
, mPossibility(1e+02f)
, mLifeTime(0.0f)
, mFadeInTime(0.0f)
, mStartDelay(0.0f)
, x1a8_(false)
, x1a9_(false) {}

SLdrPickupMP1::~SLdrPickupMP1() {}

void SLdrPickupMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPickupMP1::Load(SLdrPickupMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x70e39ec6:
      SLdrVector_MP1Typedef::Load(to.mCollisionExtent, in, context);
      break;
    case 0x2d644844:
      SLdrVector_MP1Typedef::Load(to.mCollisionOffset, in, context);
      break;
    case 0xbce29cb3:
      to.mModel = CObjectId(in);
      break;
    case 0x19d911b1:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0xe2a07d8e:
      to.mPickupEffect = CObjectId(in);
      break;
    case 0x853f438a:
      SLdrVector_MP1Typedef::Load(to.x80_, in, context);
      break;
    case 0xba38a80b:
      SLdrMapInfo_MP1Typedef::Load(to.mMapInfo, in, context);
      break;
    case 0x68f9d4b6:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xc79794ee:
      to.mItemType = in.ReadInt32();
      break;
    case 0x76be91d5:
      to.mCapacity = in.ReadInt32();
      break;
    case 0x9fdbd2f6:
      to.mAmount = in.ReadInt32();
      break;
    case 0xfcf349d2:
      to.mPossibility = in.ReadReal32();
      break;
    case 0x7f2aaf7d:
      to.mLifeTime = in.ReadReal32();
      break;
    case 0xef930f2b:
      to.mFadeInTime = in.ReadReal32();
      break;
    case 0x3e9f5eff:
      to.mStartDelay = in.ReadReal32();
      break;
    case 0xbd71e2f2:
      to.x1a8_ = in.ReadBool();
      break;
    case 0xf2165c6e:
      to.x1a9_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickupMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x70e39ec6:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2d644844:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x19d911b1:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x853f438a:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xba38a80b:
      size += SLdrMapInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x68f9d4b6:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPickupMP1::DeepCopyTo(const SLdrPickupMP1& from, SLdrPickupMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionExtent, to.mCollisionExtent);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionOffset, to.mCollisionOffset);
  to.mModel = from.mModel;
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  to.mPickupEffect = from.mPickupEffect;
  SLdrVector_MP1Typedef::DeepCopyTo(from.x80_, to.x80_);
  SLdrMapInfo_MP1Typedef::DeepCopyTo(from.mMapInfo, to.mMapInfo);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mItemType = from.mItemType;
  to.mCapacity = from.mCapacity;
  to.mAmount = from.mAmount;
  to.mPossibility = from.mPossibility;
  to.mLifeTime = from.mLifeTime;
  to.mFadeInTime = from.mFadeInTime;
  to.mStartDelay = from.mStartDelay;
  to.x1a8_ = from.x1a8_;
  to.x1a9_ = from.x1a9_;
}

SLdrPickupMP1 SLdrPickupMP1::MakeCopy(const SLdrPickupMP1& from) {
  SLdrPickupMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPickupMP1);
