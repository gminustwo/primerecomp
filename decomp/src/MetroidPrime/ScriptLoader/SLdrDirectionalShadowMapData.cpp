// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDirectionalShadowMapData.hpp"

SLdrDirectionalShadowMapData::SLdrDirectionalShadowMapData()
: mShadowTextureResolution(ELdrShadowTextureResolution(3))
, mShadowMapCullMode(ELdrShadowMapCullMode(2))
, x38_(3.5e+02f)
, mShadowMapCascadeCount(ELdrShadowMapCascadeCount(3))
, x3d_(true) {}

SLdrDirectionalShadowMapData::~SLdrDirectionalShadowMapData() {}

void SLdrDirectionalShadowMapData::Load(SLdrDirectionalShadowMapData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1044199d:
      NScriptLoader::LoadValues(to.x0_, in, context);
      break;
    case 0xca810fa6:
      SLdrShadowMapDepthBias::Load(to.mShadowMapDepthBias, in, context);
      break;
    case 0xf6a7cca4:
      to.mShadowTextureResolution = LdrToEnum_ShadowTextureResolution(in);
      break;
    case 0x8e4b7af8:
      to.mShadowMapCullMode = LdrToEnum_ShadowMapCullMode(in);
      break;
    case 0x46f0f490:
      to.x38_ = in.ReadReal32();
      break;
    case 0x82d3adfe:
      to.mShadowMapCascadeCount = LdrToEnum_ShadowMapCascadeCount(in);
      break;
    case 0x6173a5ec:
      to.x3d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDirectionalShadowMapData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1044199d:
      NScriptLoader::AddValuesSize< float >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0xca810fa6:
      size += SLdrShadowMapDepthBias::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDirectionalShadowMapData::DeepCopyTo(const SLdrDirectionalShadowMapData& from, SLdrDirectionalShadowMapData& to) {
  to.x0_ = from.x0_;
  SLdrShadowMapDepthBias::DeepCopyTo(from.mShadowMapDepthBias, to.mShadowMapDepthBias);
  to.mShadowTextureResolution = from.mShadowTextureResolution;
  to.mShadowMapCullMode = from.mShadowMapCullMode;
  to.x38_ = from.x38_;
  to.mShadowMapCascadeCount = from.mShadowMapCascadeCount;
  to.x3d_ = from.x3d_;
}

SLdrDirectionalShadowMapData SLdrDirectionalShadowMapData::MakeCopy(const SLdrDirectionalShadowMapData& from) {
  SLdrDirectionalShadowMapData copy;
  DeepCopyTo(from, copy);
  return copy;
}
