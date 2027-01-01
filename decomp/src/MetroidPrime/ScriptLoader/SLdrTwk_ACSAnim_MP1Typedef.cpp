// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_ACSAnim_MP1Typedef.hpp"

SLdrTwk_ACSAnim_MP1Typedef::SLdrTwk_ACSAnim_MP1Typedef()
: mGunMotion(rstl::string_l("motion"))
, mGrappleArm(rstl::string_l("grappleArm"))
, mRightHand(rstl::string_l("rightHand"))
, mPowerBeam(rstl::string_l("powerGun"))
, mIceBeam(rstl::string_l("powerGun"))
, mWaveBeam(rstl::string_l("powerGun"))
, mPlasmaBeam(rstl::string_l("powerGun"))
, mPhazonBeam(rstl::string_l("powerGun")) {}

SLdrTwk_ACSAnim_MP1Typedef::~SLdrTwk_ACSAnim_MP1Typedef() {}

void SLdrTwk_ACSAnim_MP1Typedef::Load(SLdrTwk_ACSAnim_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xee912b1e:
      to.mGunMotion = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x43cba958:
      to.mGrappleArm = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x9192eac8:
      to.mRightHand = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x503e319e:
      to.mPowerBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x4aa26154:
      to.mIceBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x8101c765:
      to.mWaveBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xfa609db3:
      to.mPlasmaBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x82733f5d:
      to.mPhazonBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_ACSAnim_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTwk_ACSAnim_MP1Typedef::DeepCopyTo(const SLdrTwk_ACSAnim_MP1Typedef& from, SLdrTwk_ACSAnim_MP1Typedef& to) {
  NScriptLoader::DeepCopy(from.mGunMotion, to.mGunMotion);
  NScriptLoader::DeepCopy(from.mGrappleArm, to.mGrappleArm);
  NScriptLoader::DeepCopy(from.mRightHand, to.mRightHand);
  NScriptLoader::DeepCopy(from.mPowerBeam, to.mPowerBeam);
  NScriptLoader::DeepCopy(from.mIceBeam, to.mIceBeam);
  NScriptLoader::DeepCopy(from.mWaveBeam, to.mWaveBeam);
  NScriptLoader::DeepCopy(from.mPlasmaBeam, to.mPlasmaBeam);
  NScriptLoader::DeepCopy(from.mPhazonBeam, to.mPhazonBeam);
}

SLdrTwk_ACSAnim_MP1Typedef SLdrTwk_ACSAnim_MP1Typedef::MakeCopy(const SLdrTwk_ACSAnim_MP1Typedef& from) {
  SLdrTwk_ACSAnim_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
