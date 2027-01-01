// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightStatic.hpp"

SLdrLightStatic::SLdrLightStatic()
: x160_(0)
, mRenderTargetScene(ELdrRenderTargetScene(0))
, x168_(false)
, x169_(true)
, x16a_(false) {}

SLdrLightStatic::~SLdrLightStatic() {}

void SLdrLightStatic::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLightStatic::Load(SLdrLightStatic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa35b13e6:
      SLdrLightShape::Load(to.mLightShape, in, context);
      break;
    case 0xebae52b2:
      SLdrLightDistanceAttenuation::Load(to.mLightDistanceAttenuation, in, context);
      break;
    case 0x664b1a7c:
      SLdrLightAngleAttenuation::Load(to.mLightAngleAttenuation, in, context);
      break;
    case 0x8b76d48e:
      SLdrLightColors::Load(to.mLightColors, in, context);
      break;
    case 0xdd21d666:
      SLdrLumaIntensity::Load(to.mLumaIntensity, in, context);
      break;
    case 0x21f525ea:
      SLdrLightReflectionProbeInfluence::Load(to.mLightReflectionProbeInfluence, in, context);
      break;
    case 0xf939c307:
      SLdrLightFlags::Load(to.mLightFlags, in, context);
      break;
    case 0x3a6a74af:
      SLdrLightingSetFlags::Load(to.mLightingSetFlags, in, context);
      break;
    case 0x85d7c41d:
      SLdrLightGobo::Load(to.mLightGobo, in, context);
      break;
    case 0x6db05694:
      SLdrPointShadowMapData::Load(to.mPointShadowMapData, in, context);
      break;
    case 0x510d27c6:
      SLdrSpotShadowMapData::Load(to.mSpotShadowMapData, in, context);
      break;
    case 0xd1714ee9:
      SLdrDirectionalShadowMapData::Load(to.mDirectionalShadowMapData, in, context);
      break;
    case 0x52d4c579:
      to.x160_ = in.ReadInt32();
      break;
    case 0x7c3cd2ce:
      to.mRenderTargetScene = LdrToEnum_RenderTargetScene(in);
      break;
    case 0x6c1d6c28:
      to.x168_ = in.ReadBool();
      break;
    case 0xf10ea1b7:
      to.x169_ = in.ReadBool();
      break;
    case 0x163bbc26:
      to.x16a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightStatic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa35b13e6:
      size += SLdrLightShape::CalculateAllocatedMemorySize(in);
      break;
    case 0xebae52b2:
      size += SLdrLightDistanceAttenuation::CalculateAllocatedMemorySize(in);
      break;
    case 0x664b1a7c:
      size += SLdrLightAngleAttenuation::CalculateAllocatedMemorySize(in);
      break;
    case 0x8b76d48e:
      size += SLdrLightColors::CalculateAllocatedMemorySize(in);
      break;
    case 0xdd21d666:
      size += SLdrLumaIntensity::CalculateAllocatedMemorySize(in);
      break;
    case 0x21f525ea:
      size += SLdrLightReflectionProbeInfluence::CalculateAllocatedMemorySize(in);
      break;
    case 0xf939c307:
      size += SLdrLightFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0x3a6a74af:
      size += SLdrLightingSetFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0x85d7c41d:
      size += SLdrLightGobo::CalculateAllocatedMemorySize(in);
      break;
    case 0x6db05694:
      size += SLdrPointShadowMapData::CalculateAllocatedMemorySize(in);
      break;
    case 0x510d27c6:
      size += SLdrSpotShadowMapData::CalculateAllocatedMemorySize(in);
      break;
    case 0xd1714ee9:
      size += SLdrDirectionalShadowMapData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLightStatic::DeepCopyTo(const SLdrLightStatic& from, SLdrLightStatic& to) {
  SLdrLightShape::DeepCopyTo(from.mLightShape, to.mLightShape);
  SLdrLightDistanceAttenuation::DeepCopyTo(from.mLightDistanceAttenuation, to.mLightDistanceAttenuation);
  SLdrLightAngleAttenuation::DeepCopyTo(from.mLightAngleAttenuation, to.mLightAngleAttenuation);
  SLdrLightColors::DeepCopyTo(from.mLightColors, to.mLightColors);
  SLdrLumaIntensity::DeepCopyTo(from.mLumaIntensity, to.mLumaIntensity);
  SLdrLightReflectionProbeInfluence::DeepCopyTo(from.mLightReflectionProbeInfluence, to.mLightReflectionProbeInfluence);
  SLdrLightFlags::DeepCopyTo(from.mLightFlags, to.mLightFlags);
  SLdrLightingSetFlags::DeepCopyTo(from.mLightingSetFlags, to.mLightingSetFlags);
  SLdrLightGobo::DeepCopyTo(from.mLightGobo, to.mLightGobo);
  SLdrPointShadowMapData::DeepCopyTo(from.mPointShadowMapData, to.mPointShadowMapData);
  SLdrSpotShadowMapData::DeepCopyTo(from.mSpotShadowMapData, to.mSpotShadowMapData);
  SLdrDirectionalShadowMapData::DeepCopyTo(from.mDirectionalShadowMapData, to.mDirectionalShadowMapData);
  to.x160_ = from.x160_;
  to.mRenderTargetScene = from.mRenderTargetScene;
  to.x168_ = from.x168_;
  to.x169_ = from.x169_;
  to.x16a_ = from.x16a_;
}

SLdrLightStatic SLdrLightStatic::MakeCopy(const SLdrLightStatic& from) {
  SLdrLightStatic copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLightStatic);
