// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWallCrawlerSwarmMP1.hpp"

SLdrWallCrawlerSwarmMP1::SLdrWallCrawlerSwarmMP1()
: mLaunchAnim(rstl::string_l("B_rollforward_parasite"))
, mAttractAnim(rstl::string_l(""))
, mPart1(CObjectId::Invalid())
, mPart2(CObjectId::Invalid())
, mPart3(CObjectId::Invalid())
, mPart4(CObjectId::Invalid())
, mLaunchSfx(CObjectId::Invalid())
, mScatterSfx(CObjectId::Invalid())
, x290_(CObjectId::Invalid())
, x2a0_(CDataEnumValue::Invalid())
, x2a4_(CObjectId::Invalid())
, x2b4_(CDataEnumValue::Invalid())
, x2b8_(CObjectId::Invalid())
, x2c8_(CDataEnumValue::Invalid())
, x2cc_(0.3f)
, mFlavor(0)
, mCrabDamageCooldown(1.0f)
, mBoidRadius(0.3f)
, mTouchRadius(0.7f)
, mPlayerTouchRadius(0.0f)
, mAnimPlaybackSpeed(3.0f)
, mNumBoids(50)
, mMaxCreatedBoids(0)
, mSeparationRadius(2.5f)
, mCohesionMagnitude(1.0f)
, mAlignmentWeight(0.7f)
, mSeparationMagnitude(0.4f)
, mMoveToWaypointWeight(0.7f)
, mAttractionMagnitude(0.7f)
, mAttractionRadius(1e+01f)
, mBoidGenRate(6.0f)
, mMaxLaunches(5)
, mScarabBoxMargin(0.0f)
, mScarabScatterXYVelocity(1.0f)
, mScarabTimeToExplode(0.0f) {}

SLdrWallCrawlerSwarmMP1::~SLdrWallCrawlerSwarmMP1() {}

void SLdrWallCrawlerSwarmMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrWallCrawlerSwarmMP1::Load(SLdrWallCrawlerSwarmMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x836cdad6:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0x00502feb:
      to.mLaunchAnim = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xd991a440:
      to.mAttractAnim = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x2a0f3c8f:
      to.mPart1 = CObjectId(in);
      break;
    case 0x51d7ee72:
      to.mPart2 = CObjectId(in);
      break;
    case 0x3f6591a1:
      to.mPart3 = CObjectId(in);
      break;
    case 0xa6a18707:
      to.mPart4 = CObjectId(in);
      break;
    case 0x09e5247d:
      to.mLaunchSfx = CObjectId(in);
      break;
    case 0xcf5865db:
      to.mScatterSfx = CObjectId(in);
      break;
    case 0x7048cf75:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x80fcb638:
      SLdrContactDamage_MP1Typedef::Load(to.mCrabDamage, in, context);
      break;
    case 0x2352ef44:
      SLdrContactDamage_MP1Typedef::Load(to.mScarabExplodeDamage, in, context);
      break;
    case 0xa4f8d03c:
      SLdrHealth_MP1Typedef::Load(to.mHealth, in, context);
      break;
    case 0xdf05fa41:
      SLdrVulnerability_MP1Typedef::Load(to.mVulnerability, in, context);
      break;
    case 0xda39fb52:
      to.x290_ = CObjectId(in);
      break;
    case 0x3ea66222:
      to.x2a0_ = CDataEnumValue(in);
      break;
    case 0xb71cd7fa:
      to.x2a4_ = CObjectId(in);
      break;
    case 0x661bc4b3:
      to.x2b4_ = CDataEnumValue(in);
      break;
    case 0x720256c4:
      to.x2b8_ = CObjectId(in);
      break;
    case 0x66de1fe8:
      to.x2c8_ = CDataEnumValue(in);
      break;
    case 0xff7aa927:
      to.x2cc_ = in.ReadReal32();
      break;
    case 0x22cbe048:
      to.mFlavor = in.ReadInt32();
      break;
    case 0x414dc067:
      to.mCrabDamageCooldown = in.ReadReal32();
      break;
    case 0x47e71d6b:
      to.mBoidRadius = in.ReadReal32();
      break;
    case 0x5477cd2b:
      to.mTouchRadius = in.ReadReal32();
      break;
    case 0xa71fd8ab:
      to.mPlayerTouchRadius = in.ReadReal32();
      break;
    case 0x7dbe958e:
      to.mAnimPlaybackSpeed = in.ReadReal32();
      break;
    case 0xe7d5ca65:
      to.mNumBoids = in.ReadInt32();
      break;
    case 0x50cbe365:
      to.mMaxCreatedBoids = in.ReadInt32();
      break;
    case 0xa22a680d:
      to.mSeparationRadius = in.ReadReal32();
      break;
    case 0xcd2fd80c:
      to.mCohesionMagnitude = in.ReadReal32();
      break;
    case 0xad0a3348:
      to.mAlignmentWeight = in.ReadReal32();
      break;
    case 0xd1a52aa8:
      to.mSeparationMagnitude = in.ReadReal32();
      break;
    case 0xaccbdfd4:
      to.mMoveToWaypointWeight = in.ReadReal32();
      break;
    case 0xbabeeb07:
      to.mAttractionMagnitude = in.ReadReal32();
      break;
    case 0x6f021b78:
      to.mAttractionRadius = in.ReadReal32();
      break;
    case 0xdecdb0fe:
      to.mBoidGenRate = in.ReadReal32();
      break;
    case 0x54761284:
      to.mMaxLaunches = in.ReadInt32();
      break;
    case 0x162c721c:
      to.mScarabBoxMargin = in.ReadReal32();
      break;
    case 0x7ab4ee2f:
      to.mScarabScatterXYVelocity = in.ReadReal32();
      break;
    case 0xc4dbffbf:
      to.mScarabTimeToExplode = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWallCrawlerSwarmMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x836cdad6:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x7048cf75:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x80fcb638:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2352ef44:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa4f8d03c:
      size += SLdrHealth_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xdf05fa41:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrWallCrawlerSwarmMP1::DeepCopyTo(const SLdrWallCrawlerSwarmMP1& from, SLdrWallCrawlerSwarmMP1& to) {
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  NScriptLoader::DeepCopy(from.mLaunchAnim, to.mLaunchAnim);
  NScriptLoader::DeepCopy(from.mAttractAnim, to.mAttractAnim);
  to.mPart1 = from.mPart1;
  to.mPart2 = from.mPart2;
  to.mPart3 = from.mPart3;
  to.mPart4 = from.mPart4;
  to.mLaunchSfx = from.mLaunchSfx;
  to.mScatterSfx = from.mScatterSfx;
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mCrabDamage, to.mCrabDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mScarabExplodeDamage, to.mScarabExplodeDamage);
  SLdrHealth_MP1Typedef::DeepCopyTo(from.mHealth, to.mHealth);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mVulnerability, to.mVulnerability);
  to.x290_ = from.x290_;
  to.x2a0_ = from.x2a0_;
  to.x2a4_ = from.x2a4_;
  to.x2b4_ = from.x2b4_;
  to.x2b8_ = from.x2b8_;
  to.x2c8_ = from.x2c8_;
  to.x2cc_ = from.x2cc_;
  to.mFlavor = from.mFlavor;
  to.mCrabDamageCooldown = from.mCrabDamageCooldown;
  to.mBoidRadius = from.mBoidRadius;
  to.mTouchRadius = from.mTouchRadius;
  to.mPlayerTouchRadius = from.mPlayerTouchRadius;
  to.mAnimPlaybackSpeed = from.mAnimPlaybackSpeed;
  to.mNumBoids = from.mNumBoids;
  to.mMaxCreatedBoids = from.mMaxCreatedBoids;
  to.mSeparationRadius = from.mSeparationRadius;
  to.mCohesionMagnitude = from.mCohesionMagnitude;
  to.mAlignmentWeight = from.mAlignmentWeight;
  to.mSeparationMagnitude = from.mSeparationMagnitude;
  to.mMoveToWaypointWeight = from.mMoveToWaypointWeight;
  to.mAttractionMagnitude = from.mAttractionMagnitude;
  to.mAttractionRadius = from.mAttractionRadius;
  to.mBoidGenRate = from.mBoidGenRate;
  to.mMaxLaunches = from.mMaxLaunches;
  to.mScarabBoxMargin = from.mScarabBoxMargin;
  to.mScarabScatterXYVelocity = from.mScarabScatterXYVelocity;
  to.mScarabTimeToExplode = from.mScarabTimeToExplode;
}

SLdrWallCrawlerSwarmMP1 SLdrWallCrawlerSwarmMP1::MakeCopy(const SLdrWallCrawlerSwarmMP1& from) {
  SLdrWallCrawlerSwarmMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrWallCrawlerSwarmMP1);
