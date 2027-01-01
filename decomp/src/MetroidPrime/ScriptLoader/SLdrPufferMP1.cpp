// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPufferMP1.hpp"

SLdrPufferMP1::SLdrPufferMP1()
: mCloudEffect(CObjectId::Invalid())
, mCloudSteam(CObjectId::Invalid())
, mSfxId(CObjectId::Invalid())
, mHoverSpeed(3.0f)
, x3bc_(0.5f)
, x3c0_(true)
, x3c1_(false)
, x3c2_(false) {}

SLdrPufferMP1::~SLdrPufferMP1() {}

void SLdrPufferMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPufferMP1::Load(SLdrPufferMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbe45f1f9:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x04444d2e:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xf8275166:
      to.mCloudEffect = CObjectId(in);
      break;
    case 0x10677e2d:
      to.mCloudSteam = CObjectId(in);
      break;
    case 0x25f8c87e:
      to.mSfxId = CObjectId(in);
      break;
    case 0x6abd013a:
      SLdrContactDamage_MP1Typedef::Load(to.mCloudDamage, in, context);
      break;
    case 0xc56f4322:
      SLdrContactDamage_MP1Typedef::Load(to.mExplosionDamage, in, context);
      break;
    case 0x8946780a:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x1b0ea5d8:
      to.mHoverSpeed = in.ReadReal32();
      break;
    case 0x82edca18:
      to.x3bc_ = in.ReadReal32();
      break;
    case 0x5b432ebc:
      to.x3c0_ = in.ReadBool();
      break;
    case 0xd8deef96:
      to.x3c1_ = in.ReadBool();
      break;
    case 0xbc161211:
      to.x3c2_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPufferMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbe45f1f9:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x04444d2e:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6abd013a:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc56f4322:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8946780a:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPufferMP1::DeepCopyTo(const SLdrPufferMP1& from, SLdrPufferMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mCloudEffect = from.mCloudEffect;
  to.mCloudSteam = from.mCloudSteam;
  to.mSfxId = from.mSfxId;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mCloudDamage, to.mCloudDamage);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mExplosionDamage, to.mExplosionDamage);
  to.mSpline = from.mSpline;
  to.mHoverSpeed = from.mHoverSpeed;
  to.x3bc_ = from.x3bc_;
  to.x3c0_ = from.x3c0_;
  to.x3c1_ = from.x3c1_;
  to.x3c2_ = from.x3c2_;
}

SLdrPufferMP1 SLdrPufferMP1::MakeCopy(const SLdrPufferMP1& from) {
  SLdrPufferMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPufferMP1);
