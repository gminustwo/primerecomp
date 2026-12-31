// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_ProjectileEnergyLevel_MP1Typedef.hpp"

SLdrTwk_ProjectileEnergyLevel_MP1Typedef::SLdrTwk_ProjectileEnergyLevel_MP1Typedef()
: mNormal(rstl::string_l("PowerBeam"))
, mCharged(rstl::string_l("PwrCharge1")) {}

SLdrTwk_ProjectileEnergyLevel_MP1Typedef::~SLdrTwk_ProjectileEnergyLevel_MP1Typedef() {}

void SLdrTwk_ProjectileEnergyLevel_MP1Typedef::Load(SLdrTwk_ProjectileEnergyLevel_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfc91c9f7:
      to.mNormal = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xc89e7ae6:
      to.mCharged = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_ProjectileEnergyLevel_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTwk_ProjectileEnergyLevel_MP1Typedef::DeepCopyTo(const SLdrTwk_ProjectileEnergyLevel_MP1Typedef& from, SLdrTwk_ProjectileEnergyLevel_MP1Typedef& to) {
  NScriptLoader::DeepCopy(from.mNormal, to.mNormal);
  NScriptLoader::DeepCopy(from.mCharged, to.mCharged);
}

SLdrTwk_ProjectileEnergyLevel_MP1Typedef SLdrTwk_ProjectileEnergyLevel_MP1Typedef::MakeCopy(const SLdrTwk_ProjectileEnergyLevel_MP1Typedef& from) {
  SLdrTwk_ProjectileEnergyLevel_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
