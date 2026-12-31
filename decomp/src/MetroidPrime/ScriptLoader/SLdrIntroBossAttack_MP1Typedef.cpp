// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIntroBossAttack_MP1Typedef.hpp"

SLdrIntroBossAttack_MP1Typedef::SLdrIntroBossAttack_MP1Typedef()
: mContactFxId(CObjectId::Invalid())
, mPulseFxId(CObjectId::Invalid())
, mTextureId(CObjectId::Invalid())
, mGlowTextureId(CObjectId::Invalid())
, mBeamAttributes(0)
, mLength(1e+01f)
, mRadius(0.1f)
, mExpansionSpeed(1.0f)
, mLifeTime(1e+01f)
, mPulseSpeed(1e+01f)
, mShutdownTime(1.0f)
, mContactFxScale(1.0f)
, mPulseFxScale(1.0f)
, mTravelSpeed(1e+01f)
, x88_(true) {}

SLdrIntroBossAttack_MP1Typedef::~SLdrIntroBossAttack_MP1Typedef() {}

void SLdrIntroBossAttack_MP1Typedef::Load(SLdrIntroBossAttack_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x26e11820:
      to.mContactFxId = CObjectId(in);
      break;
    case 0x5cd90d50:
      to.mPulseFxId = CObjectId(in);
      break;
    case 0xa2886b59:
      to.mTextureId = CObjectId(in);
      break;
    case 0x3fd508c7:
      to.mGlowTextureId = CObjectId(in);
      break;
    case 0xa2b44f27:
      SLdrColor_MP1Typedef::Load(to.mInnerColor, in, context);
      break;
    case 0x5dc19a1e:
      SLdrColor_MP1Typedef::Load(to.mOuterColor, in, context);
      break;
    case 0xf9b29360:
      to.mBeamAttributes = in.ReadInt32();
      break;
    case 0xcc548aa2:
      to.mLength = in.ReadReal32();
      break;
    case 0x6178680a:
      to.mRadius = in.ReadReal32();
      break;
    case 0x767a77e9:
      to.mExpansionSpeed = in.ReadReal32();
      break;
    case 0x91a5c032:
      to.mLifeTime = in.ReadReal32();
      break;
    case 0x9cc19f2f:
      to.mPulseSpeed = in.ReadReal32();
      break;
    case 0xe6de558a:
      to.mShutdownTime = in.ReadReal32();
      break;
    case 0x8c4fbebd:
      to.mContactFxScale = in.ReadReal32();
      break;
    case 0xed4bd9cd:
      to.mPulseFxScale = in.ReadReal32();
      break;
    case 0x16fc8d3f:
      to.mTravelSpeed = in.ReadReal32();
      break;
    case 0x7000c872:
      to.x88_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIntroBossAttack_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa2b44f27:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5dc19a1e:
      size += SLdrColor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrIntroBossAttack_MP1Typedef::DeepCopyTo(const SLdrIntroBossAttack_MP1Typedef& from, SLdrIntroBossAttack_MP1Typedef& to) {
  to.mContactFxId = from.mContactFxId;
  to.mPulseFxId = from.mPulseFxId;
  to.mTextureId = from.mTextureId;
  to.mGlowTextureId = from.mGlowTextureId;
  SLdrColor_MP1Typedef::DeepCopyTo(from.mInnerColor, to.mInnerColor);
  SLdrColor_MP1Typedef::DeepCopyTo(from.mOuterColor, to.mOuterColor);
  to.mBeamAttributes = from.mBeamAttributes;
  to.mLength = from.mLength;
  to.mRadius = from.mRadius;
  to.mExpansionSpeed = from.mExpansionSpeed;
  to.mLifeTime = from.mLifeTime;
  to.mPulseSpeed = from.mPulseSpeed;
  to.mShutdownTime = from.mShutdownTime;
  to.mContactFxScale = from.mContactFxScale;
  to.mPulseFxScale = from.mPulseFxScale;
  to.mTravelSpeed = from.mTravelSpeed;
  to.x88_ = from.x88_;
}

SLdrIntroBossAttack_MP1Typedef SLdrIntroBossAttack_MP1Typedef::MakeCopy(const SLdrIntroBossAttack_MP1Typedef& from) {
  SLdrIntroBossAttack_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
