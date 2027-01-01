// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterRenderVolume.hpp"

SLdrWaterRenderVolume::SLdrWaterRenderVolume()
: x8_(CObjectId::Invalid())
, x18_(CObjectId::Invalid()) {}

SLdrWaterRenderVolume::~SLdrWaterRenderVolume() {}

void SLdrWaterRenderVolume::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrWaterRenderVolume::Load(SLdrWaterRenderVolume& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x736e5890:
      to.x8_ = CObjectId(in);
      break;
    case 0x7470b292:
      to.x18_ = CObjectId(in);
      break;
    case 0x54f39685:
      SLdrWaterFeatureFlags::Load(to.mWaterFeatureFlags, in, context);
      break;
    case 0x30fbb790:
      SLdrWaterWaveParams::Load(to.x34_, in, context);
      break;
    case 0x0951bf3e:
      SLdrWaterWaveParams::Load(to.x48_, in, context);
      break;
    case 0xd1e9d29d:
      SLdrWaterMaterialData::Load(to.mWaterMaterialData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterRenderVolume::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x54f39685:
      size += SLdrWaterFeatureFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0x30fbb790:
      size += SLdrWaterWaveParams::CalculateAllocatedMemorySize(in);
      break;
    case 0x0951bf3e:
      size += SLdrWaterWaveParams::CalculateAllocatedMemorySize(in);
      break;
    case 0xd1e9d29d:
      size += SLdrWaterMaterialData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrWaterRenderVolume::DeepCopyTo(const SLdrWaterRenderVolume& from, SLdrWaterRenderVolume& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  SLdrWaterFeatureFlags::DeepCopyTo(from.mWaterFeatureFlags, to.mWaterFeatureFlags);
  SLdrWaterWaveParams::DeepCopyTo(from.x34_, to.x34_);
  SLdrWaterWaveParams::DeepCopyTo(from.x48_, to.x48_);
  SLdrWaterMaterialData::DeepCopyTo(from.mWaterMaterialData, to.mWaterMaterialData);
}

SLdrWaterRenderVolume SLdrWaterRenderVolume::MakeCopy(const SLdrWaterRenderVolume& from) {
  SLdrWaterRenderVolume copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrWaterRenderVolume);
