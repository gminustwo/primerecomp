// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEyeBallMP1.hpp"

SLdrEyeBallMP1::SLdrEyeBallMP1()
: mProjectile(CObjectId::Invalid())
, mBeamContactFxId(CObjectId::Invalid())
, mBeamPulseFxId(CObjectId::Invalid())
, mBeamTextureId(CObjectId::Invalid())
, mBeamGlowTextureId(CObjectId::Invalid())
, mAnim0(rstl::string_l(""))
, mAnim1(rstl::string_l(""))
, mAnim2(rstl::string_l(""))
, mAnim3(rstl::string_l(""))
, mBeamSfx(CObjectId::Invalid())
, x3e8_(CObjectId::Invalid())
, mFlavor(0)
, mAttackDelay(3.0f)
, mAttackStartTime(3.0f)
, mAttackDisabled(false) {}

SLdrEyeBallMP1::~SLdrEyeBallMP1() {}

void SLdrEyeBallMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEyeBallMP1::Load(SLdrEyeBallMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfe08cd70:
      to.mProjectile = CObjectId(in);
      break;
    case 0x965a3dd9:
      to.mBeamContactFxId = CObjectId(in);
      break;
    case 0x9a1c6be5:
      to.mBeamPulseFxId = CObjectId(in);
      break;
    case 0xa94fec62:
      to.mBeamTextureId = CObjectId(in);
      break;
    case 0x6c7822a7:
      to.mBeamGlowTextureId = CObjectId(in);
      break;
    case 0x60dc8b99:
      to.mAnim0 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x63de5e53:
      to.mAnim1 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb3798bc0:
      to.mAnim2 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xed038e5c:
      to.mAnim3 = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xabece50e:
      to.mBeamSfx = CObjectId(in);
      break;
    case 0x575e667f:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xf4e44be3:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xee3d4010:
      SLdrContactDamage_MP1Typedef::Load(to.mProjectileDamage, in, context);
      break;
    case 0x6e98a6c4:
      to.x3e8_ = CObjectId(in);
      break;
    case 0xe1769593:
      to.mFlavor = in.ReadInt32();
      break;
    case 0xb964d609:
      to.mAttackDelay = in.ReadReal32();
      break;
    case 0x62d9ddda:
      to.mAttackStartTime = in.ReadReal32();
      break;
    case 0x75d67efd:
      to.mAttackDisabled = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEyeBallMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x575e667f:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf4e44be3:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xee3d4010:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrEyeBallMP1::DeepCopyTo(const SLdrEyeBallMP1& from, SLdrEyeBallMP1& to) {
  to.mProjectile = from.mProjectile;
  to.mBeamContactFxId = from.mBeamContactFxId;
  to.mBeamPulseFxId = from.mBeamPulseFxId;
  to.mBeamTextureId = from.mBeamTextureId;
  to.mBeamGlowTextureId = from.mBeamGlowTextureId;
  NScriptLoader::DeepCopy(from.mAnim0, to.mAnim0);
  NScriptLoader::DeepCopy(from.mAnim1, to.mAnim1);
  NScriptLoader::DeepCopy(from.mAnim2, to.mAnim2);
  NScriptLoader::DeepCopy(from.mAnim3, to.mAnim3);
  to.mBeamSfx = from.mBeamSfx;
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mProjectileDamage, to.mProjectileDamage);
  to.x3e8_ = from.x3e8_;
  to.mFlavor = from.mFlavor;
  to.mAttackDelay = from.mAttackDelay;
  to.mAttackStartTime = from.mAttackStartTime;
  to.mAttackDisabled = from.mAttackDisabled;
}

SLdrEyeBallMP1 SLdrEyeBallMP1::MakeCopy(const SLdrEyeBallMP1& from) {
  SLdrEyeBallMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEyeBallMP1);
