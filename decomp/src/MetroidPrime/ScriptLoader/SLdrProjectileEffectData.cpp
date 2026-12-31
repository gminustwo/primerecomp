// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileEffectData.hpp"

SLdrProjectileEffectData::SLdrProjectileEffectData()
: x0_(CObjectId::Invalid())
, x10_(false) {}

SLdrProjectileEffectData::~SLdrProjectileEffectData() {}

void SLdrProjectileEffectData::Load(SLdrProjectileEffectData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbe31caf2:
      to.x0_ = CObjectId(in);
      break;
    case 0x23fc48aa:
      to.x10_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileEffectData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrProjectileEffectData::DeepCopyTo(const SLdrProjectileEffectData& from, SLdrProjectileEffectData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
}

SLdrProjectileEffectData SLdrProjectileEffectData::MakeCopy(const SLdrProjectileEffectData& from) {
  SLdrProjectileEffectData copy;
  DeepCopyTo(from, copy);
  return copy;
}
