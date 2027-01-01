// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlatformMP1.hpp"

SLdrPlatformMP1::SLdrPlatformMP1()
: mModel(CObjectId::Invalid())
, mDcln(CObjectId::Invalid())
, mSpeed(1.0f)
, mXrayAlpha(1.0f)
, mMaxRainSplashes(200)
, mRainGenRate(20)
, x1f8_(1.0f)
, mReceiveDecal(ELdrReceiveDecal(0))
, mDetectCollision(false)
, mRainSplashes(false)
, x1ff_(false)
, x200_(false)
, x201_(false)
, x202_(false)
, x203_(false)
, x204_(false)
, x205_(false)
, x206_(false) {}

SLdrPlatformMP1::~SLdrPlatformMP1() {}

void SLdrPlatformMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlatformMP1::Load(SLdrPlatformMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9559238b:
      SLdrVector_MP1Typedef::Load(to.mCollisionExtent, in, context);
      break;
    case 0x0f09935d:
      SLdrVector_MP1Typedef::Load(to.mCollisionOffset, in, context);
      break;
    case 0xf8b4c8da:
      to.mModel = CObjectId(in);
      break;
    case 0xcee67c05:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0x02d5ab29:
      to.mDcln = CObjectId(in);
      break;
    case 0x11d0467f:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x212369fa:
      SLdrHealth_MP1Typedef::Load(to.mHealth, in, context);
      break;
    case 0xc98fd09f:
      SLdrVulnerability_MP1Typedef::Load(to.mVulnerability, in, context);
      break;
    case 0x38b9856f:
      to.mSpeed = in.ReadReal32();
      break;
    case 0xdf21c501:
      to.mXrayAlpha = in.ReadReal32();
      break;
    case 0x31e38f13:
      to.mMaxRainSplashes = in.ReadInt32();
      break;
    case 0x91f8dc26:
      to.mRainGenRate = in.ReadInt32();
      break;
    case 0x2f0fb48c:
      to.x1f8_ = in.ReadReal32();
      break;
    case 0x1db693e4:
      to.mReceiveDecal = LdrToEnum_ReceiveDecal(in);
      break;
    case 0xf7c92b61:
      to.mDetectCollision = in.ReadBool();
      break;
    case 0xaa44ac1e:
      to.mRainSplashes = in.ReadBool();
      break;
    case 0x5c088728:
      to.x1ff_ = in.ReadBool();
      break;
    case 0x5830c3e0:
      to.x200_ = in.ReadBool();
      break;
    case 0x5395b360:
      to.x201_ = in.ReadBool();
      break;
    case 0x7e9d6b15:
      to.x202_ = in.ReadBool();
      break;
    case 0x5ecb519b:
      to.x203_ = in.ReadBool();
      break;
    case 0x38b9580b:
      to.x204_ = in.ReadBool();
      break;
    case 0x8baf6d3b:
      to.x205_ = in.ReadBool();
      break;
    case 0x2d83aa2d:
      to.x206_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlatformMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9559238b:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0f09935d:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xcee67c05:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x11d0467f:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x212369fa:
      size += SLdrHealth_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc98fd09f:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPlatformMP1::DeepCopyTo(const SLdrPlatformMP1& from, SLdrPlatformMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionExtent, to.mCollisionExtent);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionOffset, to.mCollisionOffset);
  to.mModel = from.mModel;
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  to.mDcln = from.mDcln;
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrHealth_MP1Typedef::DeepCopyTo(from.mHealth, to.mHealth);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mVulnerability, to.mVulnerability);
  to.mSpeed = from.mSpeed;
  to.mXrayAlpha = from.mXrayAlpha;
  to.mMaxRainSplashes = from.mMaxRainSplashes;
  to.mRainGenRate = from.mRainGenRate;
  to.x1f8_ = from.x1f8_;
  to.mReceiveDecal = from.mReceiveDecal;
  to.mDetectCollision = from.mDetectCollision;
  to.mRainSplashes = from.mRainSplashes;
  to.x1ff_ = from.x1ff_;
  to.x200_ = from.x200_;
  to.x201_ = from.x201_;
  to.x202_ = from.x202_;
  to.x203_ = from.x203_;
  to.x204_ = from.x204_;
  to.x205_ = from.x205_;
  to.x206_ = from.x206_;
}

SLdrPlatformMP1 SLdrPlatformMP1::MakeCopy(const SLdrPlatformMP1& from) {
  SLdrPlatformMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlatformMP1);
