// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_BombExplosion_MP1Typedef.hpp"

SLdrTwk_BombExplosion_MP1Typedef::SLdrTwk_BombExplosion_MP1Typedef()
: mBombSet(rstl::string_l("BombSet"))
, mBombExplode(rstl::string_l("BombExplo"))
, mBombAttract(rstl::string_l("BombAttract")) {}

SLdrTwk_BombExplosion_MP1Typedef::~SLdrTwk_BombExplosion_MP1Typedef() {}

void SLdrTwk_BombExplosion_MP1Typedef::Load(SLdrTwk_BombExplosion_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf1328480:
      to.mBombSet = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xc71eacf1:
      to.mBombExplode = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x588b5a65:
      to.mBombAttract = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_BombExplosion_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTwk_BombExplosion_MP1Typedef::DeepCopyTo(const SLdrTwk_BombExplosion_MP1Typedef& from, SLdrTwk_BombExplosion_MP1Typedef& to) {
  NScriptLoader::DeepCopy(from.mBombSet, to.mBombSet);
  NScriptLoader::DeepCopy(from.mBombExplode, to.mBombExplode);
  NScriptLoader::DeepCopy(from.mBombAttract, to.mBombAttract);
}

SLdrTwk_BombExplosion_MP1Typedef SLdrTwk_BombExplosion_MP1Typedef::MakeCopy(const SLdrTwk_BombExplosion_MP1Typedef& from) {
  SLdrTwk_BombExplosion_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
