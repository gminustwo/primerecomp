// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_GunRes_MP1Typedef.hpp"

SLdrTwk_GunRes_MP1Typedef::SLdrTwk_GunRes_MP1Typedef()
: mHoloTransition(rstl::string_l("holoTransition"))
, mPowerBombExplode(rstl::string_l("PowerBombExplo"))
, mPowerBombSecondary(rstl::string_l("PowerBombSecondary")) {}

SLdrTwk_GunRes_MP1Typedef::~SLdrTwk_GunRes_MP1Typedef() {}

void SLdrTwk_GunRes_MP1Typedef::Load(SLdrTwk_GunRes_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xff25382c:
      SLdrTwk_ACSAnim_MP1Typedef::Load(to.mTwk_ACSAnim, in, context);
      break;
    case 0xd72a9134:
      to.mHoloTransition = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb8ea215f:
      SLdrTwk_BombExplosion_MP1Typedef::Load(to.mTwk_BombExplosion, in, context);
      break;
    case 0x515d9078:
      to.mPowerBombExplode = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x1764e4c8:
      to.mPowerBombSecondary = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x1f1ba9d0:
      SLdrTwk_TBeamData_MP1Typedef::Load(to.mPowerBeam, in, context);
      break;
    case 0x3ad40037:
      SLdrTwk_TBeamData_MP1Typedef::Load(to.mIceBeam, in, context);
      break;
    case 0xea8eaa13:
      SLdrTwk_TBeamData_MP1Typedef::Load(to.mWaveBeam, in, context);
      break;
    case 0x62a3813a:
      SLdrTwk_TBeamData_MP1Typedef::Load(to.mPlasmaBeam, in, context);
      break;
    case 0xb3f8e25c:
      SLdrTwk_TBeamData_MP1Typedef::Load(to.mPhazonBeam, in, context);
      break;
    case 0xb6ae864d:
      SLdrTwk_MuzzleEffect_MP1Typedef::Load(to.mMuzzle, in, context);
      break;
    case 0x3bed1d4b:
      SLdrTwk_MuzzleEffect_MP1Typedef::Load(to.mCharge, in, context);
      break;
    case 0x9e5d24c6:
      SLdrTwk_MuzzleEffect_MP1Typedef::Load(to.mAuxMuzzle, in, context);
      break;
    case 0xa8bb11bf:
      SLdrTwk_Grapple_Beam_Resource_MP1Typedef::Load(to.mTwk_Grapple_Beam_Resource, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_GunRes_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xff25382c:
      size += SLdrTwk_ACSAnim_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb8ea215f:
      size += SLdrTwk_BombExplosion_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1f1ba9d0:
      size += SLdrTwk_TBeamData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3ad40037:
      size += SLdrTwk_TBeamData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xea8eaa13:
      size += SLdrTwk_TBeamData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x62a3813a:
      size += SLdrTwk_TBeamData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb3f8e25c:
      size += SLdrTwk_TBeamData_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb6ae864d:
      size += SLdrTwk_MuzzleEffect_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3bed1d4b:
      size += SLdrTwk_MuzzleEffect_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x9e5d24c6:
      size += SLdrTwk_MuzzleEffect_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xa8bb11bf:
      size += SLdrTwk_Grapple_Beam_Resource_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_GunRes_MP1Typedef::DeepCopyTo(const SLdrTwk_GunRes_MP1Typedef& from, SLdrTwk_GunRes_MP1Typedef& to) {
  SLdrTwk_ACSAnim_MP1Typedef::DeepCopyTo(from.mTwk_ACSAnim, to.mTwk_ACSAnim);
  NScriptLoader::DeepCopy(from.mHoloTransition, to.mHoloTransition);
  SLdrTwk_BombExplosion_MP1Typedef::DeepCopyTo(from.mTwk_BombExplosion, to.mTwk_BombExplosion);
  NScriptLoader::DeepCopy(from.mPowerBombExplode, to.mPowerBombExplode);
  NScriptLoader::DeepCopy(from.mPowerBombSecondary, to.mPowerBombSecondary);
  SLdrTwk_TBeamData_MP1Typedef::DeepCopyTo(from.mPowerBeam, to.mPowerBeam);
  SLdrTwk_TBeamData_MP1Typedef::DeepCopyTo(from.mIceBeam, to.mIceBeam);
  SLdrTwk_TBeamData_MP1Typedef::DeepCopyTo(from.mWaveBeam, to.mWaveBeam);
  SLdrTwk_TBeamData_MP1Typedef::DeepCopyTo(from.mPlasmaBeam, to.mPlasmaBeam);
  SLdrTwk_TBeamData_MP1Typedef::DeepCopyTo(from.mPhazonBeam, to.mPhazonBeam);
  SLdrTwk_MuzzleEffect_MP1Typedef::DeepCopyTo(from.mMuzzle, to.mMuzzle);
  SLdrTwk_MuzzleEffect_MP1Typedef::DeepCopyTo(from.mCharge, to.mCharge);
  SLdrTwk_MuzzleEffect_MP1Typedef::DeepCopyTo(from.mAuxMuzzle, to.mAuxMuzzle);
  SLdrTwk_Grapple_Beam_Resource_MP1Typedef::DeepCopyTo(from.mTwk_Grapple_Beam_Resource, to.mTwk_Grapple_Beam_Resource);
}

SLdrTwk_GunRes_MP1Typedef SLdrTwk_GunRes_MP1Typedef::MakeCopy(const SLdrTwk_GunRes_MP1Typedef& from) {
  SLdrTwk_GunRes_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
