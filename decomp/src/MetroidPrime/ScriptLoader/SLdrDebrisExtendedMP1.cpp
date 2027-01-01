// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDebrisExtendedMP1.hpp"

SLdrDebrisExtendedMP1::SLdrDebrisExtendedMP1()
: mModel(CObjectId::Invalid())
, mParticle0(CObjectId::Invalid())
, mParticle1(CObjectId::Invalid())
, mParticle2(CObjectId::Invalid())
, mLinConeAngle(1.8e+02f)
, mLinMinMag(5.0f)
, mLinMaxMag(15.0f)
, mAngMinMag(1.0f)
, mAngMaxMag(1.2f)
, mMinDuration(2.0f)
, mMaxDuration(3.0f)
, mColorInT(1e+01f)
, mColorOutT(8e+01f)
, mScaleOutStartT(8e+01f)
, mRestitution(0.375f)
, mDownwardSpeed(25.0f)
, mParticleOr0(0)
, mParticleOr1(0)
, mParticleOr2(0)
, x204_(0.3f)
, mParticle1GlobalTranslation(false)
, mDeferDeleteTillParticle1Done(false)
, mParticle2GlobalTranslation(false)
, mDeferDeleteTillParticle2Done(false)
, mSolid(true)
, mDieOnProjectile(false)
, mNoBounce(false)
, x20f_(false)
, x210_(false) {}

SLdrDebrisExtendedMP1::~SLdrDebrisExtendedMP1() {}

void SLdrDebrisExtendedMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDebrisExtendedMP1::Load(SLdrDebrisExtendedMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe7dcc8f5:
      SLdrColor_MP1Typedef::Load(to.mColor, in, context);
      break;
    case 0x5c36d14a:
      SLdrColor_MP1Typedef::Load(to.mEndsColor, in, context);
      break;
    case 0x6c45e38b:
      SLdrVector_MP1Typedef::Load(to.mEndScale, in, context);
      break;
    case 0x73e8defb:
      SLdrVector_MP1Typedef::Load(to.mLocalOffset, in, context);
      break;
    case 0x872c1c80:
      to.mModel = CObjectId(in);
      break;
    case 0xfc9f1c26:
      to.mParticle0 = CObjectId(in);
      break;
    case 0x928892d1:
      SLdrVector_MP1Typedef::Load(to.mParticle0Scale, in, context);
      break;
    case 0xd6e9493b:
      to.mParticle1 = CObjectId(in);
      break;
    case 0x6ce10f29:
      SLdrVector_MP1Typedef::Load(to.mParticle1Scale, in, context);
      break;
    case 0xc4e8ccb1:
      to.mParticle2 = CObjectId(in);
      break;
    case 0x8a187623:
      SLdrVector_MP1Typedef::Load(to.mParticle2Scale, in, context);
      break;
    case 0x9cb2835f:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xee4e0178:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x6e1aa0c5:
      to.mLinConeAngle = in.ReadReal32();
      break;
    case 0x2252ab56:
      to.mLinMinMag = in.ReadReal32();
      break;
    case 0xb571f55d:
      to.mLinMaxMag = in.ReadReal32();
      break;
    case 0x6ef5aef9:
      to.mAngMinMag = in.ReadReal32();
      break;
    case 0x9485dd24:
      to.mAngMaxMag = in.ReadReal32();
      break;
    case 0xacc8126f:
      to.mMinDuration = in.ReadReal32();
      break;
    case 0xae94af48:
      to.mMaxDuration = in.ReadReal32();
      break;
    case 0xe5ca9d6a:
      to.mColorInT = in.ReadReal32();
      break;
    case 0x1f759cd4:
      to.mColorOutT = in.ReadReal32();
      break;
    case 0x09ea3dd4:
      to.mScaleOutStartT = in.ReadReal32();
      break;
    case 0xdfb5f6e4:
      to.mRestitution = in.ReadReal32();
      break;
    case 0x8bb1a26c:
      to.mDownwardSpeed = in.ReadReal32();
      break;
    case 0x263695bb:
      to.mParticleOr0 = in.ReadInt32();
      break;
    case 0x1d49f9a2:
      to.mParticleOr1 = in.ReadInt32();
      break;
    case 0x887352f8:
      to.mParticleOr2 = in.ReadInt32();
      break;
    case 0xdecdd667:
      to.x204_ = in.ReadReal32();
      break;
    case 0x91a25c66:
      to.mParticle1GlobalTranslation = in.ReadBool();
      break;
    case 0xd891009f:
      to.mDeferDeleteTillParticle1Done = in.ReadBool();
      break;
    case 0x6897e408:
      to.mParticle2GlobalTranslation = in.ReadBool();
      break;
    case 0x1bd842ef:
      to.mDeferDeleteTillParticle2Done = in.ReadBool();
      break;
    case 0x09b48e83:
      to.mSolid = in.ReadBool();
      break;
    case 0x04f5980b:
      to.mDieOnProjectile = in.ReadBool();
      break;
    case 0xd410cdd1:
      to.mNoBounce = in.ReadBool();
      break;
    case 0xd65239ec:
      to.x20f_ = in.ReadBool();
      break;
    case 0x6aa7016d:
      to.x210_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDebrisExtendedMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe7dcc8f5:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5c36d14a:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6c45e38b:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x73e8defb:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x928892d1:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6ce10f29:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8a187623:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9cb2835f:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xee4e0178:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDebrisExtendedMP1::DeepCopyTo(const SLdrDebrisExtendedMP1& from, SLdrDebrisExtendedMP1& to) {
  SLdrColor_MP1Typedef::DeepCopyTo(from.mColor, to.mColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mEndsColor, to.mEndsColor);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mEndScale, to.mEndScale);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mLocalOffset, to.mLocalOffset);
  to.mModel = from.mModel;
  to.mParticle0 = from.mParticle0;
  SLdrVector_MP1Typedef::DeepCopyTo(from.mParticle0Scale, to.mParticle0Scale);
  to.mParticle1 = from.mParticle1;
  SLdrVector_MP1Typedef::DeepCopyTo(from.mParticle1Scale, to.mParticle1Scale);
  to.mParticle2 = from.mParticle2;
  SLdrVector_MP1Typedef::DeepCopyTo(from.mParticle2Scale, to.mParticle2Scale);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mSpline = from.mSpline;
  to.mLinConeAngle = from.mLinConeAngle;
  to.mLinMinMag = from.mLinMinMag;
  to.mLinMaxMag = from.mLinMaxMag;
  to.mAngMinMag = from.mAngMinMag;
  to.mAngMaxMag = from.mAngMaxMag;
  to.mMinDuration = from.mMinDuration;
  to.mMaxDuration = from.mMaxDuration;
  to.mColorInT = from.mColorInT;
  to.mColorOutT = from.mColorOutT;
  to.mScaleOutStartT = from.mScaleOutStartT;
  to.mRestitution = from.mRestitution;
  to.mDownwardSpeed = from.mDownwardSpeed;
  to.mParticleOr0 = from.mParticleOr0;
  to.mParticleOr1 = from.mParticleOr1;
  to.mParticleOr2 = from.mParticleOr2;
  to.x204_ = from.x204_;
  to.mParticle1GlobalTranslation = from.mParticle1GlobalTranslation;
  to.mDeferDeleteTillParticle1Done = from.mDeferDeleteTillParticle1Done;
  to.mParticle2GlobalTranslation = from.mParticle2GlobalTranslation;
  to.mDeferDeleteTillParticle2Done = from.mDeferDeleteTillParticle2Done;
  to.mSolid = from.mSolid;
  to.mDieOnProjectile = from.mDieOnProjectile;
  to.mNoBounce = from.mNoBounce;
  to.x20f_ = from.x20f_;
  to.x210_ = from.x210_;
}

SLdrDebrisExtendedMP1 SLdrDebrisExtendedMP1::MakeCopy(const SLdrDebrisExtendedMP1& from) {
  SLdrDebrisExtendedMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDebrisExtendedMP1);
