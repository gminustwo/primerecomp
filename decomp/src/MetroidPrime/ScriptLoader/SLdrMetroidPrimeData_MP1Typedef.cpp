// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMetroidPrimeData_MP1Typedef.hpp"

SLdrMetroidPrimeData_MP1Typedef::SLdrMetroidPrimeData_MP1Typedef()
: x0_(CObjectId::Invalid())
, x10_(CObjectId::Invalid())
, x20_(CObjectId::Invalid())
, x30_(CObjectId::Invalid())
, x40_(CObjectId::Invalid())
, x50_(CObjectId::Invalid())
, x60_(CObjectId::Invalid())
, xc0c_(CObjectId::Invalid())
, x1188_(1)
, x118c_(0.75f)
, x1190_(true) {}

SLdrMetroidPrimeData_MP1Typedef::~SLdrMetroidPrimeData_MP1Typedef() {}

void SLdrMetroidPrimeData_MP1Typedef::Load(SLdrMetroidPrimeData_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1d7a1ccc:
      to.x0_ = CObjectId(in);
      break;
    case 0x5dd37934:
      to.x10_ = CObjectId(in);
      break;
    case 0xaec37287:
      to.x20_ = CObjectId(in);
      break;
    case 0x8f0cd6eb:
      to.x30_ = CObjectId(in);
      break;
    case 0x8ece51d1:
      to.x40_ = CObjectId(in);
      break;
    case 0x047ca031:
      to.x50_ = CObjectId(in);
      break;
    case 0x31f3a3f5:
      to.x60_ = CObjectId(in);
      break;
    case 0xfda9224f:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x29b8bcdd:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xc68f7444:
      SLdrIdleCameraShakeData_MP1Typedef::Load(to.x368_, in, context);
      break;
    case 0x6eb06a10:
      SLdrIdleCameraShakeData_MP1Typedef::Load(to.x408_, in, context);
      break;
    case 0xf44484fd:
      SLdrIdleCameraShakeData_MP1Typedef::Load(to.x4a8_, in, context);
      break;
    case 0x656af105:
      SLdrIceAttack_MP1Typedef::Load(to.mIceAttack, in, context);
      break;
    case 0x6a5a1bfe:
      SLdrIcePQAttack_MP1Typedef::Load(to.x5fc_, in, context);
      break;
    case 0x194f407d:
      SLdrIcePQAttack_MP1Typedef::Load(to.x780_, in, context);
      break;
    case 0x6e48d90d:
      SLdrIcePQAttack_MP1Typedef::Load(to.x904_, in, context);
      break;
    case 0x728f76b5:
      SLdrIcePQAttack_MP1Typedef::Load(to.xa88_, in, context);
      break;
    case 0xc068e1dc:
      to.xc0c_ = CObjectId(in);
      break;
    case 0xa8498f31:
      SLdrContactDamage_MP1Typedef::Load(to.xc1c_, in, context);
      break;
    case 0x7e2497cf:
      SLdrIdleCameraShakeData_MP1Typedef::Load(to.xc44_, in, context);
      break;
    case 0x12afbb39:
      SLdrContactDamage_MP1Typedef::Load(to.xce4_, in, context);
      break;
    case 0x714e39b0:
      SLdrIdleCameraShakeData_MP1Typedef::Load(to.xd0c_, in, context);
      break;
    case 0x77e825d1:
      SLdrPoisonMissileCloud_MP1Typedef::Load(to.mPoisonMissileCloud, in, context);
      break;
    case 0x8741933d:
      SLdrContactDamage_MP1Typedef::Load(to.xe48_, in, context);
      break;
    case 0xfec95531:
      SLdrIdleCameraShakeData_MP1Typedef::Load(to.xe70_, in, context);
      break;
    case 0x98b8c8f2:
      SLdrIceVulnerability_MP1Typedef::Load(to.xf10_, in, context);
      break;
    case 0xf201cbd0:
      SLdrIceVulnerability_MP1Typedef::Load(to.xfa0_, in, context);
      break;
    case 0xd04a0e06:
      SLdrIceVulnerability_MP1Typedef::Load(to.x1030_, in, context);
      break;
    case 0x0e1fd36d:
      SLdrIceVulnerability_MP1Typedef::Load(to.x10c0_, in, context);
      break;
    case 0x17725c91:
      SLdrProjectedShadowDataMP1::Load(to.mProjectedShadowDataMP1, in, context);
      break;
    case 0x0bcabefa:
      SLdrMaterialVariableInfoMP1::Load(to.mMaterialVariableInfoMP1, in, context);
      break;
    case 0xa0d617e5:
      to.x1188_ = in.ReadInt32();
      break;
    case 0x4b136eab:
      to.x118c_ = in.ReadReal32();
      break;
    case 0xe9944327:
      to.x1190_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMetroidPrimeData_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfda9224f:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x29b8bcdd:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xc68f7444:
      size += SLdrIdleCameraShakeData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6eb06a10:
      size += SLdrIdleCameraShakeData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf44484fd:
      size += SLdrIdleCameraShakeData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x656af105:
      size += SLdrIceAttack_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6a5a1bfe:
      size += SLdrIcePQAttack_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x194f407d:
      size += SLdrIcePQAttack_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x6e48d90d:
      size += SLdrIcePQAttack_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x728f76b5:
      size += SLdrIcePQAttack_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa8498f31:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x7e2497cf:
      size += SLdrIdleCameraShakeData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x12afbb39:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x714e39b0:
      size += SLdrIdleCameraShakeData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x77e825d1:
      size += SLdrPoisonMissileCloud_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x8741933d:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xfec95531:
      size += SLdrIdleCameraShakeData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x98b8c8f2:
      size += SLdrIceVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xf201cbd0:
      size += SLdrIceVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xd04a0e06:
      size += SLdrIceVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0e1fd36d:
      size += SLdrIceVulnerability_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x17725c91:
      size += SLdrProjectedShadowDataMP1::CalculateAllocatedMemorySize(in);
      break;
    case 0x0bcabefa:
      size += SLdrMaterialVariableInfoMP1::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMetroidPrimeData_MP1Typedef::DeepCopyTo(const SLdrMetroidPrimeData_MP1Typedef& from, SLdrMetroidPrimeData_MP1Typedef& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
  to.x30_ = from.x30_;
  to.x40_ = from.x40_;
  to.x50_ = from.x50_;
  to.x60_ = from.x60_;
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrIdleCameraShakeData_MP1Typedef::DeepCopyTo(from.x368_, to.x368_);
  SLdrIdleCameraShakeData_MP1Typedef::DeepCopyTo(from.x408_, to.x408_);
  SLdrIdleCameraShakeData_MP1Typedef::DeepCopyTo(from.x4a8_, to.x4a8_);
  SLdrIceAttack_MP1Typedef::DeepCopyTo(from.mIceAttack, to.mIceAttack);
  SLdrIcePQAttack_MP1Typedef::DeepCopyTo(from.x5fc_, to.x5fc_);
  SLdrIcePQAttack_MP1Typedef::DeepCopyTo(from.x780_, to.x780_);
  SLdrIcePQAttack_MP1Typedef::DeepCopyTo(from.x904_, to.x904_);
  SLdrIcePQAttack_MP1Typedef::DeepCopyTo(from.xa88_, to.xa88_);
  to.xc0c_ = from.xc0c_;
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.xc1c_, to.xc1c_);
  SLdrIdleCameraShakeData_MP1Typedef::DeepCopyTo(from.xc44_, to.xc44_);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.xce4_, to.xce4_);
  SLdrIdleCameraShakeData_MP1Typedef::DeepCopyTo(from.xd0c_, to.xd0c_);
  SLdrPoisonMissileCloud_MP1Typedef::DeepCopyTo(from.mPoisonMissileCloud, to.mPoisonMissileCloud);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.xe48_, to.xe48_);
  SLdrIdleCameraShakeData_MP1Typedef::DeepCopyTo(from.xe70_, to.xe70_);
  SLdrIceVulnerability_MP1Typedef::DeepCopyTo(from.xf10_, to.xf10_);
  SLdrIceVulnerability_MP1Typedef::DeepCopyTo(from.xfa0_, to.xfa0_);
  SLdrIceVulnerability_MP1Typedef::DeepCopyTo(from.x1030_, to.x1030_);
  SLdrIceVulnerability_MP1Typedef::DeepCopyTo(from.x10c0_, to.x10c0_);
  SLdrProjectedShadowDataMP1::DeepCopyTo(from.mProjectedShadowDataMP1, to.mProjectedShadowDataMP1);
  SLdrMaterialVariableInfoMP1::DeepCopyTo(from.mMaterialVariableInfoMP1, to.mMaterialVariableInfoMP1);
  to.x1188_ = from.x1188_;
  to.x118c_ = from.x118c_;
  to.x1190_ = from.x1190_;
}

SLdrMetroidPrimeData_MP1Typedef SLdrMetroidPrimeData_MP1Typedef::MakeCopy(const SLdrMetroidPrimeData_MP1Typedef& from) {
  SLdrMetroidPrimeData_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
