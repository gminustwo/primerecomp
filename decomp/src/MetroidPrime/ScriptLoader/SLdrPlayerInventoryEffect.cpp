// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerInventoryEffect.hpp"

SLdrPlayerInventoryEffect::SLdrPlayerInventoryEffect()
: x0_(CDataEnumValue::Invalid())
, x3c_(0.0f) {}

SLdrPlayerInventoryEffect::~SLdrPlayerInventoryEffect() {}

void SLdrPlayerInventoryEffect::Load(SLdrPlayerInventoryEffect& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x57d58ec0:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0xadc7383f:
      SLdrExplosionData::Load(to.mExplosionData, in, context);
      break;
    case 0x61910128:
      to.x3c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerInventoryEffect::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xadc7383f:
      size += SLdrExplosionData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPlayerInventoryEffect::DeepCopyTo(const SLdrPlayerInventoryEffect& from, SLdrPlayerInventoryEffect& to) {
  to.x0_ = from.x0_;
  SLdrExplosionData::DeepCopyTo(from.mExplosionData, to.mExplosionData);
  to.x3c_ = from.x3c_;
}

SLdrPlayerInventoryEffect SLdrPlayerInventoryEffect::MakeCopy(const SLdrPlayerInventoryEffect& from) {
  SLdrPlayerInventoryEffect copy;
  DeepCopyTo(from, copy);
  return copy;
}
