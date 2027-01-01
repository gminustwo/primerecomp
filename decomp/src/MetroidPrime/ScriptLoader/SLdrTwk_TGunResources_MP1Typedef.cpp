// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_TGunResources_MP1Typedef.hpp"

SLdrTwk_TGunResources_MP1Typedef::SLdrTwk_TGunResources_MP1Typedef()
: mPowerBeam(rstl::string_l("PowerBeam"))
, mIceBeam(rstl::string_l("IceBeam"))
, mWaveBeam(rstl::string_l("WaveBeam"))
, mPlasmaBeam(rstl::string_l("PlasmaBeam"))
, mPhazonBeam(rstl::string_l("PhazonBeam")) {}

SLdrTwk_TGunResources_MP1Typedef::~SLdrTwk_TGunResources_MP1Typedef() {}

void SLdrTwk_TGunResources_MP1Typedef::Load(SLdrTwk_TGunResources_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x456a7126:
      to.mPowerBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x7f41b5cb:
      to.mIceBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb257f39f:
      to.mWaveBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xc8051f0e:
      to.mPlasmaBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xd3e80c23:
      to.mPhazonBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_TGunResources_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTwk_TGunResources_MP1Typedef::DeepCopyTo(const SLdrTwk_TGunResources_MP1Typedef& from, SLdrTwk_TGunResources_MP1Typedef& to) {
  NScriptLoader::DeepCopy(from.mPowerBeam, to.mPowerBeam);
  NScriptLoader::DeepCopy(from.mIceBeam, to.mIceBeam);
  NScriptLoader::DeepCopy(from.mWaveBeam, to.mWaveBeam);
  NScriptLoader::DeepCopy(from.mPlasmaBeam, to.mPlasmaBeam);
  NScriptLoader::DeepCopy(from.mPhazonBeam, to.mPhazonBeam);
}

SLdrTwk_TGunResources_MP1Typedef SLdrTwk_TGunResources_MP1Typedef::MakeCopy(const SLdrTwk_TGunResources_MP1Typedef& from) {
  SLdrTwk_TGunResources_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
