// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLiquidVolume.hpp"

SLdrLiquidVolume::SLdrLiquidVolume() {}

SLdrLiquidVolume::~SLdrLiquidVolume() {}

void SLdrLiquidVolume::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLiquidVolume::Load(SLdrLiquidVolume& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4acc0e01:
      SLdrLiquidVolumeData::Load(to.mLiquidVolumeData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLiquidVolume::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4acc0e01:
      size += SLdrLiquidVolumeData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLiquidVolume::DeepCopyTo(const SLdrLiquidVolume& from, SLdrLiquidVolume& to) {
  SLdrLiquidVolumeData::DeepCopyTo(from.mLiquidVolumeData, to.mLiquidVolumeData);
}

SLdrLiquidVolume SLdrLiquidVolume::MakeCopy(const SLdrLiquidVolume& from) {
  SLdrLiquidVolume copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLiquidVolume);
