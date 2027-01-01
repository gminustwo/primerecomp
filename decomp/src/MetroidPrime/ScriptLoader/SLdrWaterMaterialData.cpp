// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterMaterialData.hpp"

SLdrWaterMaterialData::SLdrWaterMaterialData()
: x0_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, xf0_(5.0f)
, xf4_(0.1f)
, xf8_(0.25f)
, xfc_(1.0f)
, x100_(0.25f) {}

SLdrWaterMaterialData::~SLdrWaterMaterialData() {}

void SLdrWaterMaterialData::Load(SLdrWaterMaterialData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe8969fad:
      to.x0_ = CColor4f(in);
      break;
    case 0x03e33f4b:
      SLdrWaterNormalMap::Load(to.mWaterNormalMap, in, context);
      break;
    case 0x7982e07b:
      SLdrWaterFog::Load(to.mWaterFog, in, context);
      break;
    case 0xdcee7d4d:
      SLdrWaterProjectedLightmapData::Load(to.mWaterProjectedLightmapData, in, context);
      break;
    case 0x1a6aac69:
      SLdrWaterRainDropRippleData::Load(to.mWaterRainDropRippleData, in, context);
      break;
    case 0xa57ab877:
      SLdrWaterFlow::Load(to.mWaterFlow, in, context);
      break;
    case 0x9201a855:
      to.xf0_ = in.ReadReal32();
      break;
    case 0x00c267c0:
      to.xf4_ = in.ReadReal32();
      break;
    case 0x50c8ac86:
      to.xf8_ = in.ReadReal32();
      break;
    case 0xd8afdce6:
      to.xfc_ = in.ReadReal32();
      break;
    case 0x513d8344:
      to.x100_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterMaterialData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x03e33f4b:
      size += SLdrWaterNormalMap::CalculateAllocatedMemorySize(in);
      break;
    case 0x7982e07b:
      size += SLdrWaterFog::CalculateAllocatedMemorySize(in);
      break;
    case 0xdcee7d4d:
      size += SLdrWaterProjectedLightmapData::CalculateAllocatedMemorySize(in);
      break;
    case 0x1a6aac69:
      size += SLdrWaterRainDropRippleData::CalculateAllocatedMemorySize(in);
      break;
    case 0xa57ab877:
      size += SLdrWaterFlow::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrWaterMaterialData::DeepCopyTo(const SLdrWaterMaterialData& from, SLdrWaterMaterialData& to) {
  to.x0_ = from.x0_;
  SLdrWaterNormalMap::DeepCopyTo(from.mWaterNormalMap, to.mWaterNormalMap);
  SLdrWaterFog::DeepCopyTo(from.mWaterFog, to.mWaterFog);
  SLdrWaterProjectedLightmapData::DeepCopyTo(from.mWaterProjectedLightmapData, to.mWaterProjectedLightmapData);
  SLdrWaterRainDropRippleData::DeepCopyTo(from.mWaterRainDropRippleData, to.mWaterRainDropRippleData);
  SLdrWaterFlow::DeepCopyTo(from.mWaterFlow, to.mWaterFlow);
  to.xf0_ = from.xf0_;
  to.xf4_ = from.xf4_;
  to.xf8_ = from.xf8_;
  to.xfc_ = from.xfc_;
  to.x100_ = from.x100_;
}

SLdrWaterMaterialData SLdrWaterMaterialData::MakeCopy(const SLdrWaterMaterialData& from) {
  SLdrWaterMaterialData copy;
  DeepCopyTo(from, copy);
  return copy;
}
