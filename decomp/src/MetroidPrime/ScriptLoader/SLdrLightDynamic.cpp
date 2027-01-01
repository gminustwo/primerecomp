// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightDynamic.hpp"

SLdrLightDynamic::SLdrLightDynamic()
: x388_(0)
, x38c_(0.0f)
, mRenderTargetScene(ELdrRenderTargetScene(0))
, x394_(true) {}

SLdrLightDynamic::~SLdrLightDynamic() {}

void SLdrLightDynamic::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLightDynamic::Load(SLdrLightDynamic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x31f63c93:
      SLdrLightDynamicAttributes::Load(to.mLightDynamicAttributes, in, context);
      break;
    case 0x76df827d:
      SLdrLightDistanceAttenuation::Load(to.mLightDistanceAttenuation, in, context);
      break;
    case 0xa327083f:
      SLdrLightDistanceAttenuationDynamic::Load(to.mLightDistanceAttenuationDynamic, in, context);
      break;
    case 0xf5125ed1:
      SLdrLightAngleAttenuation::Load(to.mLightAngleAttenuation, in, context);
      break;
    case 0xe2fe5508:
      SLdrLightAngleAttenuationDynamic::Load(to.mLightAngleAttenuationDynamic, in, context);
      break;
    case 0xc3eabcbf:
      SLdrLightIntensity::Load(to.mLightIntensity, in, context);
      break;
    case 0xe8a62a55:
      SLdrLightIntensityDynamic::Load(to.mLightIntensityDynamic, in, context);
      break;
    case 0xb73ed9c3:
      SLdrLightColors::Load(to.mLightColors, in, context);
      break;
    case 0xe9141c0f:
      SLdrLightColorsDynamic::Load(to.mLightColorsDynamic, in, context);
      break;
    case 0x35b27754:
      SLdrLightFlags::Load(to.mLightFlags, in, context);
      break;
    case 0x5873555d:
      SLdrLightingSetFlags::Load(to.mLightingSetFlags, in, context);
      break;
    case 0xdc7a9540:
      SLdrLightGobo::Load(to.mLightGobo, in, context);
      break;
    case 0xe48a652b:
      SLdrPointShadowMapData::Load(to.mPointShadowMapData, in, context);
      break;
    case 0x2abd3d35:
      SLdrSpotShadowMapData::Load(to.mSpotShadowMapData, in, context);
      break;
    case 0xc599b580:
      SLdrDirectionalShadowMapData::Load(to.mDirectionalShadowMapData, in, context);
      break;
    case 0x932dd7d8:
      to.x388_ = in.ReadInt32();
      break;
    case 0xdf8c3909:
      to.x38c_ = in.ReadReal32();
      break;
    case 0xfe27d246:
      to.mRenderTargetScene = LdrToEnum_RenderTargetScene(in);
      break;
    case 0x2c66744c:
      to.x394_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightDynamic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x31f63c93:
      size += SLdrLightDynamicAttributes::CalculateAllocatedMemorySize(in);
      break;
    case 0x76df827d:
      size += SLdrLightDistanceAttenuation::CalculateAllocatedMemorySize(in);
      break;
    case 0xa327083f:
      size += SLdrLightDistanceAttenuationDynamic::CalculateAllocatedMemorySize(in);
      break;
    case 0xf5125ed1:
      size += SLdrLightAngleAttenuation::CalculateAllocatedMemorySize(in);
      break;
    case 0xe2fe5508:
      size += SLdrLightAngleAttenuationDynamic::CalculateAllocatedMemorySize(in);
      break;
    case 0xc3eabcbf:
      size += SLdrLightIntensity::CalculateAllocatedMemorySize(in);
      break;
    case 0xe8a62a55:
      size += SLdrLightIntensityDynamic::CalculateAllocatedMemorySize(in);
      break;
    case 0xb73ed9c3:
      size += SLdrLightColors::CalculateAllocatedMemorySize(in);
      break;
    case 0xe9141c0f:
      size += SLdrLightColorsDynamic::CalculateAllocatedMemorySize(in);
      break;
    case 0x35b27754:
      size += SLdrLightFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0x5873555d:
      size += SLdrLightingSetFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0xdc7a9540:
      size += SLdrLightGobo::CalculateAllocatedMemorySize(in);
      break;
    case 0xe48a652b:
      size += SLdrPointShadowMapData::CalculateAllocatedMemorySize(in);
      break;
    case 0x2abd3d35:
      size += SLdrSpotShadowMapData::CalculateAllocatedMemorySize(in);
      break;
    case 0xc599b580:
      size += SLdrDirectionalShadowMapData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLightDynamic::DeepCopyTo(const SLdrLightDynamic& from, SLdrLightDynamic& to) {
  SLdrLightDynamicAttributes::DeepCopyTo(from.mLightDynamicAttributes, to.mLightDynamicAttributes);
  SLdrLightDistanceAttenuation::DeepCopyTo(from.mLightDistanceAttenuation, to.mLightDistanceAttenuation);
  SLdrLightDistanceAttenuationDynamic::DeepCopyTo(from.mLightDistanceAttenuationDynamic, to.mLightDistanceAttenuationDynamic);
  SLdrLightAngleAttenuation::DeepCopyTo(from.mLightAngleAttenuation, to.mLightAngleAttenuation);
  SLdrLightAngleAttenuationDynamic::DeepCopyTo(from.mLightAngleAttenuationDynamic, to.mLightAngleAttenuationDynamic);
  SLdrLightIntensity::DeepCopyTo(from.mLightIntensity, to.mLightIntensity);
  SLdrLightIntensityDynamic::DeepCopyTo(from.mLightIntensityDynamic, to.mLightIntensityDynamic);
  SLdrLightColors::DeepCopyTo(from.mLightColors, to.mLightColors);
  SLdrLightColorsDynamic::DeepCopyTo(from.mLightColorsDynamic, to.mLightColorsDynamic);
  SLdrLightFlags::DeepCopyTo(from.mLightFlags, to.mLightFlags);
  SLdrLightingSetFlags::DeepCopyTo(from.mLightingSetFlags, to.mLightingSetFlags);
  SLdrLightGobo::DeepCopyTo(from.mLightGobo, to.mLightGobo);
  SLdrPointShadowMapData::DeepCopyTo(from.mPointShadowMapData, to.mPointShadowMapData);
  SLdrSpotShadowMapData::DeepCopyTo(from.mSpotShadowMapData, to.mSpotShadowMapData);
  SLdrDirectionalShadowMapData::DeepCopyTo(from.mDirectionalShadowMapData, to.mDirectionalShadowMapData);
  to.x388_ = from.x388_;
  to.x38c_ = from.x38c_;
  to.mRenderTargetScene = from.mRenderTargetScene;
  to.x394_ = from.x394_;
}

SLdrLightDynamic SLdrLightDynamic::MakeCopy(const SLdrLightDynamic& from) {
  SLdrLightDynamic copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLightDynamic);
