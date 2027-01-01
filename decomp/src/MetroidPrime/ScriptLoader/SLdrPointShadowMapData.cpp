// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPointShadowMapData.hpp"

SLdrPointShadowMapData::SLdrPointShadowMapData()
: mShadowTextureResolution(ELdrShadowTextureResolution(2))
, x18_(1.0f)
, mShadowMapCullMode(ELdrShadowMapCullMode(2))
, x1d_(true) {}

SLdrPointShadowMapData::~SLdrPointShadowMapData() {}

void SLdrPointShadowMapData::Load(SLdrPointShadowMapData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc21d10d8:
      SLdrShadowTextureResolutionAuto::Load(to.mShadowTextureResolutionAuto, in, context);
      break;
    case 0xdb363a7c:
      SLdrShadowMapDepthBias::Load(to.mShadowMapDepthBias, in, context);
      break;
    case 0xf65b76fb:
      to.mShadowTextureResolution = LdrToEnum_ShadowTextureResolution(in);
      break;
    case 0x66576ec2:
      to.x18_ = in.ReadReal32();
      break;
    case 0xbe7ed385:
      to.mShadowMapCullMode = LdrToEnum_ShadowMapCullMode(in);
      break;
    case 0xa72136ea:
      to.x1d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPointShadowMapData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc21d10d8:
      size += SLdrShadowTextureResolutionAuto::CalculateAllocatedMemorySize(in);
      break;
    case 0xdb363a7c:
      size += SLdrShadowMapDepthBias::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPointShadowMapData::DeepCopyTo(const SLdrPointShadowMapData& from, SLdrPointShadowMapData& to) {
  SLdrShadowTextureResolutionAuto::DeepCopyTo(from.mShadowTextureResolutionAuto, to.mShadowTextureResolutionAuto);
  SLdrShadowMapDepthBias::DeepCopyTo(from.mShadowMapDepthBias, to.mShadowMapDepthBias);
  to.mShadowTextureResolution = from.mShadowTextureResolution;
  to.x18_ = from.x18_;
  to.mShadowMapCullMode = from.mShadowMapCullMode;
  to.x1d_ = from.x1d_;
}

SLdrPointShadowMapData SLdrPointShadowMapData::MakeCopy(const SLdrPointShadowMapData& from) {
  SLdrPointShadowMapData copy;
  DeepCopyTo(from, copy);
  return copy;
}
