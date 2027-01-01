// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterProjectedLightmapData.hpp"

SLdrWaterProjectedLightmapData::SLdrWaterProjectedLightmapData()
: x0_(CObjectId::Invalid()) {}

SLdrWaterProjectedLightmapData::~SLdrWaterProjectedLightmapData() {}

void SLdrWaterProjectedLightmapData::Load(SLdrWaterProjectedLightmapData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x797a7ff1:
      to.x0_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterProjectedLightmapData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaterProjectedLightmapData::DeepCopyTo(const SLdrWaterProjectedLightmapData& from, SLdrWaterProjectedLightmapData& to) {
  to.x0_ = from.x0_;
}

SLdrWaterProjectedLightmapData SLdrWaterProjectedLightmapData::MakeCopy(const SLdrWaterProjectedLightmapData& from) {
  SLdrWaterProjectedLightmapData copy;
  DeepCopyTo(from, copy);
  return copy;
}
