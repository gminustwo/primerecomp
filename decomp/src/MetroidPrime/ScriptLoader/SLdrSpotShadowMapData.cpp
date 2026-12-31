// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSpotShadowMapData.hpp"

SLdrSpotShadowMapData::SLdrSpotShadowMapData()
: mShadowTextureResolution(ELdrShadowTextureResolution(2))
, x18_(1.0f)
, mShadowMapCullMode(ELdrShadowMapCullMode(2))
, x1d_(true) {}

SLdrSpotShadowMapData::~SLdrSpotShadowMapData() {}

void SLdrSpotShadowMapData::Load(SLdrSpotShadowMapData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x52ebf0c3:
      SLdrShadowTextureResolutionAuto::Load(to.mShadowTextureResolutionAuto, in, context);
      break;
    case 0x0717e617:
      SLdrShadowMapDepthBias::Load(to.mShadowMapDepthBias, in, context);
      break;
    case 0xd912bdcd:
      to.mShadowTextureResolution = LdrToEnum_ShadowTextureResolution(in);
      break;
    case 0xdbce7bf2:
      to.x18_ = in.ReadReal32();
      break;
    case 0xb387de15:
      to.mShadowMapCullMode = LdrToEnum_ShadowMapCullMode(in);
      break;
    case 0xc49a9af6:
      to.x1d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSpotShadowMapData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x52ebf0c3:
      size += SLdrShadowTextureResolutionAuto::CalculateAllocatedMemorySize(in);
      break;
    case 0x0717e617:
      size += SLdrShadowMapDepthBias::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSpotShadowMapData::DeepCopyTo(const SLdrSpotShadowMapData& from, SLdrSpotShadowMapData& to) {
  SLdrShadowTextureResolutionAuto::DeepCopyTo(from.mShadowTextureResolutionAuto, to.mShadowTextureResolutionAuto);
  SLdrShadowMapDepthBias::DeepCopyTo(from.mShadowMapDepthBias, to.mShadowMapDepthBias);
  to.mShadowTextureResolution = from.mShadowTextureResolution;
  to.x18_ = from.x18_;
  to.mShadowMapCullMode = from.mShadowMapCullMode;
  to.x1d_ = from.x1d_;
}

SLdrSpotShadowMapData SLdrSpotShadowMapData::MakeCopy(const SLdrSpotShadowMapData& from) {
  SLdrSpotShadowMapData copy;
  DeepCopyTo(from, copy);
  return copy;
}
