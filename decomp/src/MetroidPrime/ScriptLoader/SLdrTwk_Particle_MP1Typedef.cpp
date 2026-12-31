// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_Particle_MP1Typedef.hpp"

SLdrTwk_Particle_MP1Typedef::SLdrTwk_Particle_MP1Typedef()
: mParticlePak(rstl::string_l("Particle"))
, mPrimaryFx(rstl::string_l("PowerBeam"))
, mSecondaryFx(rstl::string_l("GenThrust")) {}

SLdrTwk_Particle_MP1Typedef::~SLdrTwk_Particle_MP1Typedef() {}

void SLdrTwk_Particle_MP1Typedef::Load(SLdrTwk_Particle_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8f0b3061:
      to.mParticlePak = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xb8ce5a0c:
      to.mPrimaryFx = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x24a7aa93:
      to.mSecondaryFx = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_Particle_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTwk_Particle_MP1Typedef::DeepCopyTo(const SLdrTwk_Particle_MP1Typedef& from, SLdrTwk_Particle_MP1Typedef& to) {
  NScriptLoader::DeepCopy(from.mParticlePak, to.mParticlePak);
  NScriptLoader::DeepCopy(from.mPrimaryFx, to.mPrimaryFx);
  NScriptLoader::DeepCopy(from.mSecondaryFx, to.mSecondaryFx);
}

SLdrTwk_Particle_MP1Typedef SLdrTwk_Particle_MP1Typedef::MakeCopy(const SLdrTwk_Particle_MP1Typedef& from) {
  SLdrTwk_Particle_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
