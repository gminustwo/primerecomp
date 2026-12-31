// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorMP1.hpp"

SLdrActorMP1::SLdrActorMP1()
: mModel(CObjectId::Invalid())
, mMass(1.0f)
, mZMomentum(0.0f)
, mReceiveDecal(ELdrReceiveDecal(0))
, mShaderIdx(0)
, mXrayAlpha(1.0f)
, mReceiveShadowDecal(ELdrReceiveShadowDecal_MP1Enum(0))
, x218_(1.0f)
, x21c_(true)
, x21d_(true)
, x21e_(false)
, mLooping(true)
, mImmovable(true)
, mSolid(true)
, mCameraPassthrough(false)
, x223_(false)
, mNoThermalHotZ(false)
, x225_(false)
, x226_(false)
, mScaleAdvancementDelta(false)
, mMaterialFlag54(false)
, x229_(false)
, x22a_(false)
, x22b_(false)
, x22c_(true)
, x22d_(false)
, x22e_(false) {}

SLdrActorMP1::~SLdrActorMP1() {}

void SLdrActorMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrActorMP1::Load(SLdrActorMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x923e4b77:
      SLdrVector_MP1Typedef::Load(to.mCollisionExtent, in, context);
      break;
    case 0x6df679b0:
      SLdrVector_MP1Typedef::Load(to.mCollisionOffset, in, context);
      break;
    case 0xcb1c52f6:
      to.mModel = CObjectId(in);
      break;
    case 0x54446d42:
      SLdrAnimSet_MP1Typedef::Load(to.mAnimSet, in, context);
      break;
    case 0x62182732:
      SLdrHealth_MP1Typedef::Load(to.mHealth, in, context);
      break;
    case 0x26e3fbfb:
      SLdrVulnerability_MP1Typedef::Load(to.mVulnerability, in, context);
      break;
    case 0xdf6139fa:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xf3a05230:
      SLdrMapInfo_MP1Typedef::Load(to.mMapInfo, in, context);
      break;
    case 0xad16c6d5:
      SLdrMinMaxDouble::Load(to.x1f0_, in, context);
      break;
    case 0xd8d84d16:
      SLdrMinMaxDouble::Load(to.x1f8_, in, context);
      break;
    case 0x4c2bee62:
      to.mMass = in.ReadReal32();
      break;
    case 0x597d25dc:
      to.mZMomentum = in.ReadReal32();
      break;
    case 0x1285da4d:
      to.mReceiveDecal = LdrToEnum_ReceiveDecal(in);
      break;
    case 0xf4b9531e:
      to.mShaderIdx = in.ReadInt32();
      break;
    case 0x148a36f7:
      to.mXrayAlpha = in.ReadReal32();
      break;
    case 0xc1399f46:
      to.mReceiveShadowDecal = LdrToEnum_ReceiveShadowDecal_MP1Enum(in);
      break;
    case 0x79e5ebe9:
      to.x218_ = in.ReadReal32();
      break;
    case 0x2960673f:
      to.x21c_ = in.ReadBool();
      break;
    case 0x3b3ad0d2:
      to.x21d_ = in.ReadBool();
      break;
    case 0x9a25df3b:
      to.x21e_ = in.ReadBool();
      break;
    case 0x00c9d69b:
      to.mLooping = in.ReadBool();
      break;
    case 0xc2914c2a:
      to.mImmovable = in.ReadBool();
      break;
    case 0xa51570ba:
      to.mSolid = in.ReadBool();
      break;
    case 0xd74ad45c:
      to.mCameraPassthrough = in.ReadBool();
      break;
    case 0xe491f7f8:
      to.x223_ = in.ReadBool();
      break;
    case 0x088ebc48:
      to.mNoThermalHotZ = in.ReadBool();
      break;
    case 0xf5b5f14a:
      to.x225_ = in.ReadBool();
      break;
    case 0x728d88d9:
      to.x226_ = in.ReadBool();
      break;
    case 0xbda6ccd1:
      to.mScaleAdvancementDelta = in.ReadBool();
      break;
    case 0x94bcc73e:
      to.mMaterialFlag54 = in.ReadBool();
      break;
    case 0xdde673b5:
      to.x229_ = in.ReadBool();
      break;
    case 0xe4e21cd9:
      to.x22a_ = in.ReadBool();
      break;
    case 0xc336e3b7:
      to.x22b_ = in.ReadBool();
      break;
    case 0x56d399fe:
      to.x22c_ = in.ReadBool();
      break;
    case 0x91df501d:
      to.x22d_ = in.ReadBool();
      break;
    case 0xcb81906d:
      to.x22e_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x923e4b77:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6df679b0:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x54446d42:
      size += SLdrAnimSet_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x62182732:
      size += SLdrHealth_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x26e3fbfb:
      size += SLdrVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xdf6139fa:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf3a05230:
      size += SLdrMapInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xad16c6d5:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    case 0xd8d84d16:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrActorMP1::DeepCopyTo(const SLdrActorMP1& from, SLdrActorMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionExtent, to.mCollisionExtent);
  SLdrVector_MP1Typedef::DeepCopyTo(from.mCollisionOffset, to.mCollisionOffset);
  to.mModel = from.mModel;
  SLdrAnimSet_MP1Typedef::DeepCopyTo(from.mAnimSet, to.mAnimSet);
  SLdrHealth_MP1Typedef::DeepCopyTo(from.mHealth, to.mHealth);
  SLdrVulnerability_MP1Typedef::DeepCopyTo(from.mVulnerability, to.mVulnerability);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrMapInfo_MP1Typedef::DeepCopyTo(from.mMapInfo, to.mMapInfo);
  SLdrMinMaxDouble::DeepCopyTo(from.x1f0_, to.x1f0_);
  SLdrMinMaxDouble::DeepCopyTo(from.x1f8_, to.x1f8_);
  to.mMass = from.mMass;
  to.mZMomentum = from.mZMomentum;
  to.mReceiveDecal = from.mReceiveDecal;
  to.mShaderIdx = from.mShaderIdx;
  to.mXrayAlpha = from.mXrayAlpha;
  to.mReceiveShadowDecal = from.mReceiveShadowDecal;
  to.x218_ = from.x218_;
  to.x21c_ = from.x21c_;
  to.x21d_ = from.x21d_;
  to.x21e_ = from.x21e_;
  to.mLooping = from.mLooping;
  to.mImmovable = from.mImmovable;
  to.mSolid = from.mSolid;
  to.mCameraPassthrough = from.mCameraPassthrough;
  to.x223_ = from.x223_;
  to.mNoThermalHotZ = from.mNoThermalHotZ;
  to.x225_ = from.x225_;
  to.x226_ = from.x226_;
  to.mScaleAdvancementDelta = from.mScaleAdvancementDelta;
  to.mMaterialFlag54 = from.mMaterialFlag54;
  to.x229_ = from.x229_;
  to.x22a_ = from.x22a_;
  to.x22b_ = from.x22b_;
  to.x22c_ = from.x22c_;
  to.x22d_ = from.x22d_;
  to.x22e_ = from.x22e_;
}

SLdrActorMP1 SLdrActorMP1::MakeCopy(const SLdrActorMP1& from) {
  SLdrActorMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrActorMP1);
