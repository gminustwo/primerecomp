// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFishCloudMP1.hpp"

SLdrFishCloudMP1::SLdrFishCloudMP1()
: mModel(CObjectId::Invalid())
, mPart1(CObjectId::Invalid())
, mPart2(CObjectId::Invalid())
, mPart3(CObjectId::Invalid())
, mPart4(CObjectId::Invalid())
, mDeathSfx(CObjectId::Invalid())
, xd0_(0.3f)
, mNumBoids(2e+01f)
, mSpeed(3.0f)
, xdc_(0.0f)
, mSeparationRadius(2.0f)
, mCohesionMagnitude(0.4f)
, mAlignmentWeight(0.9f)
, mSeparationMagnitude(1.0f)
, mWeaponRepelMagnitude(1.0f)
, mPlayerRepelMagnitude(0.4f)
, mContainmentMagnitude(0.2f)
, mScatterVel(0.0f)
, mMaxScatterAngle(0.0f)
, mWeaponRepelDampingSpeed(0.1f)
, mPlayerRepelDampingSpeed(0.1f)
, mContainmentRadius(0.5f)
, mUpdateShift(3)
, mWeaponKillRadius(0.0f)
, mPartCount1(0)
, mPartCount2(0)
, mPartCount3(0)
, mPartCount4(0)
, x128_(1.0f)
, x12c_(1.0f)
, x130_(0.1f)
, x134_(0.15f)
, x138_(45.0f)
, x13c_(0.1f)
, x140_(15.0f)
, x144_(0.8f)
, mKillable(false)
, mRepelFromThreats(true)
, mHotInThermal(true)
, x14b_(true)
, x14c_(false)
, x14d_(false)
, x14e_(false) {}

SLdrFishCloudMP1::~SLdrFishCloudMP1() {}

void SLdrFishCloudMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFishCloudMP1::Load(SLdrFishCloudMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf70f437d:
      to.mModel = CObjectId(in);
      break;
    case 0x98076cc3:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0xefe5c988:
      SLdrColor_MP1Typedef::Load(to.mColor, in, context);
      break;
    case 0x02aacaad:
      to.mPart1 = CObjectId(in);
      break;
    case 0xec206efc:
      to.mPart2 = CObjectId(in);
      break;
    case 0xb624faa0:
      to.mPart3 = CObjectId(in);
      break;
    case 0x870d7f84:
      to.mPart4 = CObjectId(in);
      break;
    case 0xaab6c7e8:
      to.mDeathSfx = CObjectId(in);
      break;
    case 0x66317b1a:
      SLdrMinMaxDouble::Load(to.xb8_, in, context);
      break;
    case 0x9f7a5320:
      SLdrMinMaxDouble::Load(to.xc0_, in, context);
      break;
    case 0x36a7a73d:
      SLdrMinMaxDouble::Load(to.xc8_, in, context);
      break;
    case 0xcec70bc4:
      to.xd0_ = in.ReadReal32();
      break;
    case 0xd4b9975e:
      to.mNumBoids = in.ReadReal32();
      break;
    case 0xe1b07996:
      to.mSpeed = in.ReadReal32();
      break;
    case 0x1b365802:
      to.xdc_ = in.ReadReal32();
      break;
    case 0x9a5ebb73:
      to.mSeparationRadius = in.ReadReal32();
      break;
    case 0xa2197623:
      to.mCohesionMagnitude = in.ReadReal32();
      break;
    case 0xae69dd91:
      to.mAlignmentWeight = in.ReadReal32();
      break;
    case 0x56317833:
      to.mSeparationMagnitude = in.ReadReal32();
      break;
    case 0x55326c0d:
      to.mWeaponRepelMagnitude = in.ReadReal32();
      break;
    case 0x19e78861:
      to.mPlayerRepelMagnitude = in.ReadReal32();
      break;
    case 0xb5fb6859:
      to.mContainmentMagnitude = in.ReadReal32();
      break;
    case 0x659c1df4:
      to.mScatterVel = in.ReadReal32();
      break;
    case 0x30d43a04:
      to.mMaxScatterAngle = in.ReadReal32();
      break;
    case 0xd52a55fb:
      to.mWeaponRepelDampingSpeed = in.ReadReal32();
      break;
    case 0xf7e9c9a6:
      to.mPlayerRepelDampingSpeed = in.ReadReal32();
      break;
    case 0x0092453a:
      to.mContainmentRadius = in.ReadReal32();
      break;
    case 0xf9c2232d:
      to.mUpdateShift = in.ReadInt32();
      break;
    case 0xb98d3e43:
      to.mWeaponKillRadius = in.ReadReal32();
      break;
    case 0x02a0ce97:
      to.mPartCount1 = in.ReadInt32();
      break;
    case 0x9a32ee0e:
      to.mPartCount2 = in.ReadUint32();
      break;
    case 0x709c4e7e:
      to.mPartCount3 = in.ReadUint32();
      break;
    case 0xa9abf7ad:
      to.mPartCount4 = in.ReadUint32();
      break;
    case 0x430dfcd8:
      to.x128_ = in.ReadReal32();
      break;
    case 0x6c672dbc:
      to.x12c_ = in.ReadReal32();
      break;
    case 0x80e236bf:
      to.x130_ = in.ReadReal32();
      break;
    case 0x0ce12e2e:
      to.x134_ = in.ReadReal32();
      break;
    case 0x91989ec8:
      to.x138_ = in.ReadReal32();
      break;
    case 0xd197d04b:
      to.x13c_ = in.ReadReal32();
      break;
    case 0x5fc25d67:
      to.x140_ = in.ReadReal32();
      break;
    case 0xdc0c1975:
      to.x144_ = in.ReadReal32();
      break;
    case 0x07f2a3d8:
      to.mKillable = in.ReadBool();
      break;
    case 0x957d239c:
      to.mRepelFromThreats = in.ReadBool();
      break;
    case 0x49516e44:
      to.mHotInThermal = in.ReadBool();
      break;
    case 0x85287746:
      to.x14b_ = in.ReadBool();
      break;
    case 0x881fece8:
      to.x14c_ = in.ReadBool();
      break;
    case 0xb6bd9c54:
      to.x14d_ = in.ReadBool();
      break;
    case 0xbe336d94:
      to.x14e_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFishCloudMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x98076cc3:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xefe5c988:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x66317b1a:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    case 0x9f7a5320:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    case 0x36a7a73d:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFishCloudMP1::DeepCopyTo(const SLdrFishCloudMP1& from, SLdrFishCloudMP1& to) {
  to.mModel = from.mModel;
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mColor, to.mColor);
  to.mPart1 = from.mPart1;
  to.mPart2 = from.mPart2;
  to.mPart3 = from.mPart3;
  to.mPart4 = from.mPart4;
  to.mDeathSfx = from.mDeathSfx;
  SLdrMinMaxDouble::DeepCopyTo(from.xb8_, to.xb8_);
  SLdrMinMaxDouble::DeepCopyTo(from.xc0_, to.xc0_);
  SLdrMinMaxDouble::DeepCopyTo(from.xc8_, to.xc8_);
  to.xd0_ = from.xd0_;
  to.mNumBoids = from.mNumBoids;
  to.mSpeed = from.mSpeed;
  to.xdc_ = from.xdc_;
  to.mSeparationRadius = from.mSeparationRadius;
  to.mCohesionMagnitude = from.mCohesionMagnitude;
  to.mAlignmentWeight = from.mAlignmentWeight;
  to.mSeparationMagnitude = from.mSeparationMagnitude;
  to.mWeaponRepelMagnitude = from.mWeaponRepelMagnitude;
  to.mPlayerRepelMagnitude = from.mPlayerRepelMagnitude;
  to.mContainmentMagnitude = from.mContainmentMagnitude;
  to.mScatterVel = from.mScatterVel;
  to.mMaxScatterAngle = from.mMaxScatterAngle;
  to.mWeaponRepelDampingSpeed = from.mWeaponRepelDampingSpeed;
  to.mPlayerRepelDampingSpeed = from.mPlayerRepelDampingSpeed;
  to.mContainmentRadius = from.mContainmentRadius;
  to.mUpdateShift = from.mUpdateShift;
  to.mWeaponKillRadius = from.mWeaponKillRadius;
  to.mPartCount1 = from.mPartCount1;
  to.mPartCount2 = from.mPartCount2;
  to.mPartCount3 = from.mPartCount3;
  to.mPartCount4 = from.mPartCount4;
  to.x128_ = from.x128_;
  to.x12c_ = from.x12c_;
  to.x130_ = from.x130_;
  to.x134_ = from.x134_;
  to.x138_ = from.x138_;
  to.x13c_ = from.x13c_;
  to.x140_ = from.x140_;
  to.x144_ = from.x144_;
  to.mKillable = from.mKillable;
  to.mRepelFromThreats = from.mRepelFromThreats;
  to.mHotInThermal = from.mHotInThermal;
  to.x14b_ = from.x14b_;
  to.x14c_ = from.x14c_;
  to.x14d_ = from.x14d_;
  to.x14e_ = from.x14e_;
}

SLdrFishCloudMP1 SLdrFishCloudMP1::MakeCopy(const SLdrFishCloudMP1& from) {
  SLdrFishCloudMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFishCloudMP1);
