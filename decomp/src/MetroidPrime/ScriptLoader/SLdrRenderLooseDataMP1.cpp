// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderLooseDataMP1.hpp"

SLdrRenderLooseDataMP1::SLdrRenderLooseDataMP1() {}

SLdrRenderLooseDataMP1::~SLdrRenderLooseDataMP1() {}

void SLdrRenderLooseDataMP1::Load(SLdrRenderLooseDataMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbc268d2e:
      SLdrEnvFxLooseData::Load(to.mEnvFxLooseData, in, context);
      break;
    case 0x6674aef9:
      SLdrShadowDecalLooseData::Load(to.mShadowDecalLooseData, in, context);
      break;
    case 0xe80dd656:
      SLdrAshMaterialLooseData::Load(to.x94_, in, context);
      break;
    case 0x9ebab087:
      SLdrThermalVisorLooseData::Load(to.mThermalVisorLooseData, in, context);
      break;
    case 0x5f2e374b:
      SLdrIcyMaterialLooseData::Load(to.mIcyMaterialLooseData, in, context);
      break;
    case 0x2123ceef:
      SLdrSilhouetteShellMaterialLooseData::Load(to.mSilhouetteShellMaterialLooseData, in, context);
      break;
    case 0x46953d15:
      SLdrStaticVisorLooseData::Load(to.mStaticVisorLooseData, in, context);
      break;
    case 0x5c3b9682:
      SLdrSamusFaceReflectionLooseData::Load(to.mSamusFaceReflectionLooseData, in, context);
      break;
    case 0x6afb478c:
      SLdrXRayVisorLooseData::Load(to.mXRayVisorLooseData, in, context);
      break;
    case 0x5293699e:
      SLdrXRayModelMaterialData::Load(to.mXRayModelMaterialData, in, context);
      break;
    case 0x66cf0bff:
      SLdrAshMaterialLooseData::Load(to.x24c_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderLooseDataMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbc268d2e:
      size += SLdrEnvFxLooseData::CalculateAllocatedMemorySize(in);
      break;
    case 0x6674aef9:
      size += SLdrShadowDecalLooseData::CalculateAllocatedMemorySize(in);
      break;
    case 0xe80dd656:
      size += SLdrAshMaterialLooseData::CalculateAllocatedMemorySize(in);
      break;
    case 0x9ebab087:
      size += SLdrThermalVisorLooseData::CalculateAllocatedMemorySize(in);
      break;
    case 0x5f2e374b:
      size += SLdrIcyMaterialLooseData::CalculateAllocatedMemorySize(in);
      break;
    case 0x2123ceef:
      size += SLdrSilhouetteShellMaterialLooseData::CalculateAllocatedMemorySize(in);
      break;
    case 0x46953d15:
      size += SLdrStaticVisorLooseData::CalculateAllocatedMemorySize(in);
      break;
    case 0x5c3b9682:
      size += SLdrSamusFaceReflectionLooseData::CalculateAllocatedMemorySize(in);
      break;
    case 0x6afb478c:
      size += SLdrXRayVisorLooseData::CalculateAllocatedMemorySize(in);
      break;
    case 0x5293699e:
      size += SLdrXRayModelMaterialData::CalculateAllocatedMemorySize(in);
      break;
    case 0x66cf0bff:
      size += SLdrAshMaterialLooseData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRenderLooseDataMP1::DeepCopyTo(const SLdrRenderLooseDataMP1& from, SLdrRenderLooseDataMP1& to) {
  SLdrEnvFxLooseData::DeepCopyTo(from.mEnvFxLooseData, to.mEnvFxLooseData);
  SLdrShadowDecalLooseData::DeepCopyTo(from.mShadowDecalLooseData, to.mShadowDecalLooseData);
  SLdrAshMaterialLooseData::DeepCopyTo(from.x94_, to.x94_);
  SLdrThermalVisorLooseData::DeepCopyTo(from.mThermalVisorLooseData, to.mThermalVisorLooseData);
  SLdrIcyMaterialLooseData::DeepCopyTo(from.mIcyMaterialLooseData, to.mIcyMaterialLooseData);
  SLdrSilhouetteShellMaterialLooseData::DeepCopyTo(from.mSilhouetteShellMaterialLooseData, to.mSilhouetteShellMaterialLooseData);
  SLdrStaticVisorLooseData::DeepCopyTo(from.mStaticVisorLooseData, to.mStaticVisorLooseData);
  SLdrSamusFaceReflectionLooseData::DeepCopyTo(from.mSamusFaceReflectionLooseData, to.mSamusFaceReflectionLooseData);
  SLdrXRayVisorLooseData::DeepCopyTo(from.mXRayVisorLooseData, to.mXRayVisorLooseData);
  SLdrXRayModelMaterialData::DeepCopyTo(from.mXRayModelMaterialData, to.mXRayModelMaterialData);
  SLdrAshMaterialLooseData::DeepCopyTo(from.x24c_, to.x24c_);
}

SLdrRenderLooseDataMP1 SLdrRenderLooseDataMP1::MakeCopy(const SLdrRenderLooseDataMP1& from) {
  SLdrRenderLooseDataMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}
