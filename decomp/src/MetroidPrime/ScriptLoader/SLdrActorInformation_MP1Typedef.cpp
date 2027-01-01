// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorInformation_MP1Typedef.hpp"

SLdrActorInformation_MP1Typedef::SLdrActorInformation_MP1Typedef()
: mXRayModel(CObjectId::Invalid())
, mXRaySkin(CObjectId::Invalid())
, mInfraModel(CObjectId::Invalid())
, mInfraSkin(CObjectId::Invalid())
, mFrozenModel(CObjectId::Invalid())
, mFadeInTime(1.0f)
, mFadeOutTime(1.0f)
, mThermalHeat(1.0f)
, mParticleThermalHeat(1.0f)
, mSortBias(0.0f)
, mWaterSortType(ELdrWaterSortType(0))
, xdd_(true)
, mUseGlobalRenderTime(true)
, xdf_(false)
, mHotInThermal(false)
, mForceRenderUnsorted(false)
, mNoSortThermal(false)
, xe3_(true)
, xe4_(false)
, xe5_(false)
, xe6_(true) {}

SLdrActorInformation_MP1Typedef::~SLdrActorInformation_MP1Typedef() {}

void SLdrActorInformation_MP1Typedef::Load(SLdrActorInformation_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0036d778:
      to.mXRayModel = CObjectId(in);
      break;
    case 0xab68f7a7:
      to.mXRaySkin = CObjectId(in);
      break;
    case 0x802a053a:
      to.mInfraModel = CObjectId(in);
      break;
    case 0x74822f37:
      to.mInfraSkin = CObjectId(in);
      break;
    case 0x0364a97a:
      to.mFrozenModel = CObjectId(in);
      break;
    case 0x149e3cf2:
      SLdrLighting_MP1Typedef::Load(to.mLighting, in, context);
      break;
    case 0xe50d083c:
      SLdrScannable_MP1Typedef::Load(to.mScannable, in, context);
      break;
    case 0xaf510b78:
      SLdrVisor_MP1Typedef::Load(to.mVisor, in, context);
      break;
    case 0x36a5a738:
      to.mFadeInTime = in.ReadReal32();
      break;
    case 0x90075d55:
      to.mFadeOutTime = in.ReadReal32();
      break;
    case 0x1a759ffd:
      to.mThermalHeat = in.ReadReal32();
      break;
    case 0xde5135dd:
      to.mParticleThermalHeat = in.ReadReal32();
      break;
    case 0xba89b4e8:
      to.mSortBias = in.ReadReal32();
      break;
    case 0xb222556a:
      to.mWaterSortType = LdrToEnum_WaterSortType(in);
      break;
    case 0x8a410818:
      to.xdd_ = in.ReadBool();
      break;
    case 0x77066d1b:
      to.mUseGlobalRenderTime = in.ReadBool();
      break;
    case 0x7e405ee2:
      to.xdf_ = in.ReadBool();
      break;
    case 0x6251cca7:
      to.mHotInThermal = in.ReadBool();
      break;
    case 0x050751fb:
      to.mForceRenderUnsorted = in.ReadBool();
      break;
    case 0xc8ba5dc9:
      to.mNoSortThermal = in.ReadBool();
      break;
    case 0xc7b23a2c:
      to.xe3_ = in.ReadBool();
      break;
    case 0x4aca4efa:
      to.xe4_ = in.ReadBool();
      break;
    case 0x6ad8955d:
      to.xe5_ = in.ReadBool();
      break;
    case 0x61b39963:
      to.xe6_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x149e3cf2:
      size += SLdrLighting_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe50d083c:
      size += SLdrScannable_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xaf510b78:
      size += SLdrVisor_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrActorInformation_MP1Typedef::DeepCopyTo(const SLdrActorInformation_MP1Typedef& from, SLdrActorInformation_MP1Typedef& to) {
  to.mXRayModel = from.mXRayModel;
  to.mXRaySkin = from.mXRaySkin;
  to.mInfraModel = from.mInfraModel;
  to.mInfraSkin = from.mInfraSkin;
  to.mFrozenModel = from.mFrozenModel;
  SLdrLighting_MP1Typedef::DeepCopyTo(from.mLighting, to.mLighting);
  SLdrScannable_MP1Typedef::DeepCopyTo(from.mScannable, to.mScannable);
  SLdrVisor_MP1Typedef::DeepCopyTo(from.mVisor, to.mVisor);
  to.mFadeInTime = from.mFadeInTime;
  to.mFadeOutTime = from.mFadeOutTime;
  to.mThermalHeat = from.mThermalHeat;
  to.mParticleThermalHeat = from.mParticleThermalHeat;
  to.mSortBias = from.mSortBias;
  to.mWaterSortType = from.mWaterSortType;
  to.xdd_ = from.xdd_;
  to.mUseGlobalRenderTime = from.mUseGlobalRenderTime;
  to.xdf_ = from.xdf_;
  to.mHotInThermal = from.mHotInThermal;
  to.mForceRenderUnsorted = from.mForceRenderUnsorted;
  to.mNoSortThermal = from.mNoSortThermal;
  to.xe3_ = from.xe3_;
  to.xe4_ = from.xe4_;
  to.xe5_ = from.xe5_;
  to.xe6_ = from.xe6_;
}

SLdrActorInformation_MP1Typedef SLdrActorInformation_MP1Typedef::MakeCopy(const SLdrActorInformation_MP1Typedef& from) {
  SLdrActorInformation_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
