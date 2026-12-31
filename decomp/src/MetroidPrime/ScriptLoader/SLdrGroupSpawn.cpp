// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGroupSpawn.hpp"

SLdrGroupSpawn::SLdrGroupSpawn()
: x34_(false) {}

SLdrGroupSpawn::~SLdrGroupSpawn() {}

void SLdrGroupSpawn::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGroupSpawn::Load(SLdrGroupSpawn& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3aa7b003:
      SLdrSpawnOverride::Load(to.mSpawnOverride, in, context);
      break;
    case 0x63721b43:
      to.x34_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGroupSpawn::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3aa7b003:
      size += SLdrSpawnOverride::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGroupSpawn::DeepCopyTo(const SLdrGroupSpawn& from, SLdrGroupSpawn& to) {
  SLdrSpawnOverride::DeepCopyTo(from.mSpawnOverride, to.mSpawnOverride);
  to.x34_ = from.x34_;
}

SLdrGroupSpawn SLdrGroupSpawn::MakeCopy(const SLdrGroupSpawn& from) {
  SLdrGroupSpawn copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGroupSpawn);
