// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickupSpawnData.hpp"

SLdrPickupSpawnData::SLdrPickupSpawnData()
: x0_(CObjectId::Invalid())
, x10_(CObjectId::Invalid()) {}

SLdrPickupSpawnData::~SLdrPickupSpawnData() {}

void SLdrPickupSpawnData::Load(SLdrPickupSpawnData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x61936214:
      to.x0_ = CObjectId(in);
      break;
    case 0x83ce1e4c:
      to.x10_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickupSpawnData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPickupSpawnData::DeepCopyTo(const SLdrPickupSpawnData& from, SLdrPickupSpawnData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
}

SLdrPickupSpawnData SLdrPickupSpawnData::MakeCopy(const SLdrPickupSpawnData& from) {
  SLdrPickupSpawnData copy;
  DeepCopyTo(from, copy);
  return copy;
}
