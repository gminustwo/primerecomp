// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_MuzzleEffect_MP1Typedef.hpp"

SLdrTwk_MuzzleEffect_MP1Typedef::SLdrTwk_MuzzleEffect_MP1Typedef()
: mPowerBeam(rstl::string_l("PowerMuzzle"))
, mIceBeam(rstl::string_l("PowerMuzzle"))
, mWaveBeam(rstl::string_l("PowerMuzzle"))
, mPlasmaBeam(rstl::string_l("PowerMuzzle"))
, mPhazonBeam(rstl::string_l("PowerMuzzle")) {}

SLdrTwk_MuzzleEffect_MP1Typedef::~SLdrTwk_MuzzleEffect_MP1Typedef() {}

void SLdrTwk_MuzzleEffect_MP1Typedef::Load(SLdrTwk_MuzzleEffect_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8bfc7958:
      to.mPowerBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x6ca1bba4:
      to.mIceBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x49fa4374:
      to.mWaveBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xd1bef44f:
      to.mPlasmaBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x7971e009:
      to.mPhazonBeam = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_MuzzleEffect_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTwk_MuzzleEffect_MP1Typedef::DeepCopyTo(const SLdrTwk_MuzzleEffect_MP1Typedef& from, SLdrTwk_MuzzleEffect_MP1Typedef& to) {
  NScriptLoader::DeepCopy(from.mPowerBeam, to.mPowerBeam);
  NScriptLoader::DeepCopy(from.mIceBeam, to.mIceBeam);
  NScriptLoader::DeepCopy(from.mWaveBeam, to.mWaveBeam);
  NScriptLoader::DeepCopy(from.mPlasmaBeam, to.mPlasmaBeam);
  NScriptLoader::DeepCopy(from.mPhazonBeam, to.mPhazonBeam);
}

SLdrTwk_MuzzleEffect_MP1Typedef SLdrTwk_MuzzleEffect_MP1Typedef::MakeCopy(const SLdrTwk_MuzzleEffect_MP1Typedef& from) {
  SLdrTwk_MuzzleEffect_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
