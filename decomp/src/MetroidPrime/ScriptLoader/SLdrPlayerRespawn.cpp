// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerRespawn.hpp"

SLdrPlayerRespawn::SLdrPlayerRespawn()
: x48_(1.0f)
, x4c_(true)
, x4d_(true)
, x4e_(true) {}

SLdrPlayerRespawn::~SLdrPlayerRespawn() {}

void SLdrPlayerRespawn::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlayerRespawn::Load(SLdrPlayerRespawn& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb1c02d18:
      SLdrPlayerRespawnData::Load(to.mPlayerRespawnData, in, context);
      break;
    case 0x53ebdfe4:
      NScriptLoader::LoadValues(to.x20_, in, context);
      break;
    case 0xacf911eb:
      to.x48_ = in.ReadReal32();
      break;
    case 0xd8a53275:
      to.x4c_ = in.ReadBool();
      break;
    case 0x8c13a2ca:
      to.x4d_ = in.ReadBool();
      break;
    case 0xaa1e6c48:
      to.x4e_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerRespawn::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb1c02d18:
      size += SLdrPlayerRespawnData::CalculateAllocatedMemorySize(in);
      break;
    case 0x53ebdfe4:
      NScriptLoader::AddValuesSize< CGuid >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPlayerRespawn::DeepCopyTo(const SLdrPlayerRespawn& from, SLdrPlayerRespawn& to) {
  SLdrPlayerRespawnData::DeepCopyTo(from.mPlayerRespawnData, to.mPlayerRespawnData);
  to.x20_ = from.x20_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x4d_ = from.x4d_;
  to.x4e_ = from.x4e_;
}

SLdrPlayerRespawn SLdrPlayerRespawn::MakeCopy(const SLdrPlayerRespawn& from) {
  SLdrPlayerRespawn copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlayerRespawn);
