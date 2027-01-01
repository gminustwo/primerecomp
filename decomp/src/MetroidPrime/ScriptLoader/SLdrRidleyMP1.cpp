// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRidleyMP1.hpp"

SLdrRidleyMP1::SLdrRidleyMP1()
: x300_(CObjectId::Invalid())
, x310_(CObjectId::Invalid())
, x320_(CObjectId::Invalid())
, x330_(CObjectId::Invalid())
, x340_(CObjectId::Invalid())
, x350_(CObjectId::Invalid())
, x360_(CObjectId::Invalid())
, x370_(CObjectId::Invalid())
, x380_(CObjectId::Invalid())
, x390_(CObjectId::Invalid())
, x3a0_(CObjectId::Invalid())
, x3b0_(CObjectId::Invalid())
, x3c0_(CObjectId::Invalid())
, x3d0_(CObjectId::Invalid())
, x678_(1.0f)
, x67c_(1.0f)
, x680_(1.0f)
, x684_(1.0f)
, x688_(0.75f)
, x68c_(1e+01f)
, x690_(1.0f)
, x694_(1.0f)
, x698_(1.0f)
, x69c_(1.0f)
, x6a0_(75.0f) {}

SLdrRidleyMP1::~SLdrRidleyMP1() {}

void SLdrRidleyMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRidleyMP1::Load(SLdrRidleyMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb629f7d6:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x294a3067:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xa1041d81:
      to.x300_ = CObjectId(in);
      break;
    case 0x8db1624f:
      to.x310_ = CObjectId(in);
      break;
    case 0x0c71158e:
      to.x320_ = CObjectId(in);
      break;
    case 0xc530c198:
      to.x330_ = CObjectId(in);
      break;
    case 0x6cbed960:
      to.x340_ = CObjectId(in);
      break;
    case 0xae801117:
      to.x350_ = CObjectId(in);
      break;
    case 0xeb6a0fb2:
      to.x360_ = CObjectId(in);
      break;
    case 0x366b44f0:
      to.x370_ = CObjectId(in);
      break;
    case 0xb5bfaf2c:
      to.x380_ = CObjectId(in);
      break;
    case 0xdf8497e3:
      to.x390_ = CObjectId(in);
      break;
    case 0x757e5f6c:
      to.x3a0_ = CObjectId(in);
      break;
    case 0x2f747880:
      to.x3b0_ = CObjectId(in);
      break;
    case 0x89201c97:
      to.x3c0_ = CObjectId(in);
      break;
    case 0x04ebb3a2:
      to.x3d0_ = CObjectId(in);
      break;
    case 0xb7562f67:
      SLdrContactDamage_MP1Typedef::Load(to.x3e0_, in, context);
      break;
    case 0x0ac03168:
      SLdrIntroBossAttack_MP1Typedef::Load(to.mIntroBossAttack, in, context);
      break;
    case 0x59988cb2:
      SLdrContactDamage_MP1Typedef::Load(to.x494_, in, context);
      break;
    case 0xd9c55363:
      SLdrMirvMissileCameraShakeData_MP1Typedef::Load(to.x4bc_, in, context);
      break;
    case 0x8cdf5995:
      SLdrContactDamage_MP1Typedef::Load(to.x4dc_, in, context);
      break;
    case 0x0d61894a:
      SLdrMirvMissileCameraShakeData_MP1Typedef::Load(to.x504_, in, context);
      break;
    case 0xca4d7cf0:
      SLdrContactDamage_MP1Typedef::Load(to.x524_, in, context);
      break;
    case 0x802de31a:
      SLdrMirvMissileCameraShakeData_MP1Typedef::Load(to.x54c_, in, context);
      break;
    case 0xffb7935b:
      SLdrContactDamage_MP1Typedef::Load(to.x56c_, in, context);
      break;
    case 0x0302aac2:
      SLdrContactDamage_MP1Typedef::Load(to.x594_, in, context);
      break;
    case 0xb4521bdc:
      SLdrContactDamage_MP1Typedef::Load(to.x5bc_, in, context);
      break;
    case 0x7b4b81ec:
      SLdrContactDamage_MP1Typedef::Load(to.x5e4_, in, context);
      break;
    case 0xd3b4871f:
      SLdrContactDamage_MP1Typedef::Load(to.x60c_, in, context);
      break;
    case 0xef3c8e9e:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x81979f27:
      SLdrProjectedShadowDataMP1::Load(to.mProjectedShadowDataMP1, in, context);
      break;
    case 0x47121033:
      to.x678_ = in.ReadReal32();
      break;
    case 0x968a9696:
      to.x67c_ = in.ReadReal32();
      break;
    case 0x3dd7a416:
      to.x680_ = in.ReadReal32();
      break;
    case 0x9ebd6023:
      to.x684_ = in.ReadReal32();
      break;
    case 0xc464e6fc:
      to.x688_ = in.ReadReal32();
      break;
    case 0x952cde7d:
      to.x68c_ = in.ReadReal32();
      break;
    case 0xbea7d7b7:
      to.x690_ = in.ReadReal32();
      break;
    case 0x139888d3:
      to.x694_ = in.ReadReal32();
      break;
    case 0x5459d4b9:
      to.x698_ = in.ReadReal32();
      break;
    case 0x7bdade2e:
      to.x69c_ = in.ReadReal32();
      break;
    case 0xec755bd8:
      to.x6a0_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRidleyMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb629f7d6:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x294a3067:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb7562f67:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0ac03168:
      size += SLdrIntroBossAttack_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x59988cb2:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd9c55363:
      size += SLdrMirvMissileCameraShakeData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8cdf5995:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0d61894a:
      size += SLdrMirvMissileCameraShakeData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xca4d7cf0:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x802de31a:
      size += SLdrMirvMissileCameraShakeData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xffb7935b:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0302aac2:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb4521bdc:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x7b4b81ec:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd3b4871f:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xef3c8e9e:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x81979f27:
      size += SLdrProjectedShadowDataMP1::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRidleyMP1::DeepCopyTo(const SLdrRidleyMP1& from, SLdrRidleyMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.x300_ = from.x300_;
  to.x310_ = from.x310_;
  to.x320_ = from.x320_;
  to.x330_ = from.x330_;
  to.x340_ = from.x340_;
  to.x350_ = from.x350_;
  to.x360_ = from.x360_;
  to.x370_ = from.x370_;
  to.x380_ = from.x380_;
  to.x390_ = from.x390_;
  to.x3a0_ = from.x3a0_;
  to.x3b0_ = from.x3b0_;
  to.x3c0_ = from.x3c0_;
  to.x3d0_ = from.x3d0_;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x3e0_, to.x3e0_);
  SLdrIntroBossAttack_MP1Typedef::DeepCopyTo(from.mIntroBossAttack, to.mIntroBossAttack);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x494_, to.x494_);
  SLdrMirvMissileCameraShakeData_MP1Typedef::DeepCopyTo(from.x4bc_, to.x4bc_);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x4dc_, to.x4dc_);
  SLdrMirvMissileCameraShakeData_MP1Typedef::DeepCopyTo(from.x504_, to.x504_);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x524_, to.x524_);
  SLdrMirvMissileCameraShakeData_MP1Typedef::DeepCopyTo(from.x54c_, to.x54c_);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x56c_, to.x56c_);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x594_, to.x594_);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x5bc_, to.x5bc_);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x5e4_, to.x5e4_);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.x60c_, to.x60c_);
  to.mSpline = from.mSpline;
  SLdrProjectedShadowDataMP1::DeepCopyTo(from.mProjectedShadowDataMP1, to.mProjectedShadowDataMP1);
  to.x678_ = from.x678_;
  to.x67c_ = from.x67c_;
  to.x680_ = from.x680_;
  to.x684_ = from.x684_;
  to.x688_ = from.x688_;
  to.x68c_ = from.x68c_;
  to.x690_ = from.x690_;
  to.x694_ = from.x694_;
  to.x698_ = from.x698_;
  to.x69c_ = from.x69c_;
  to.x6a0_ = from.x6a0_;
}

SLdrRidleyMP1 SLdrRidleyMP1::MakeCopy(const SLdrRidleyMP1& from) {
  SLdrRidleyMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRidleyMP1);
