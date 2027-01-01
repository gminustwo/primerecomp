// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFogVolume.hpp"

SLdrFogVolume::SLdrFogVolume()
: x10_(CObjectId::Invalid())
, x58_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x1c4_(1.0f)
, mRenderTargetScene(ELdrRenderTargetScene(0))
, x1cc_(true) {}

SLdrFogVolume::~SLdrFogVolume() {}

void SLdrFogVolume::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFogVolume::Load(SLdrFogVolume& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6b4810c5:
      SLdrFogDynamicAttributes::Load(to.mFogDynamicAttributes, in, context);
      break;
    case 0xa221fedb:
      to.x10_ = CObjectId(in);
      break;
    case 0xbe6878bb:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xd3686786:
      to.x58_ = CColor4f(in);
      break;
    case 0xfac3254f:
      SLdrFogColorDynamic::Load(to.mFogColorDynamic, in, context);
      break;
    case 0xd9538d41:
      SLdrFogVolumeTexture::Load(to.mFogVolumeTexture, in, context);
      break;
    case 0xa2dc33cf:
      SLdrFogVolumeFresnel::Load(to.mFogVolumeFresnel, in, context);
      break;
    case 0x5a6f13d5:
      SLdrFogVolumeFlags::Load(to.mFogVolumeFlags, in, context);
      break;
    case 0x65632612:
      to.x1c4_ = in.ReadReal32();
      break;
    case 0x23a8e101:
      to.mRenderTargetScene = LdrToEnum_RenderTargetScene(in);
      break;
    case 0xb5cb9b50:
      to.x1cc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFogVolume::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6b4810c5:
      size += SLdrFogDynamicAttributes::CalculateAllocatedMemorySize(in);
      break;
    case 0xbe6878bb:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xfac3254f:
      size += SLdrFogColorDynamic::CalculateAllocatedMemorySize(in);
      break;
    case 0xd9538d41:
      size += SLdrFogVolumeTexture::CalculateAllocatedMemorySize(in);
      break;
    case 0xa2dc33cf:
      size += SLdrFogVolumeFresnel::CalculateAllocatedMemorySize(in);
      break;
    case 0x5a6f13d5:
      size += SLdrFogVolumeFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFogVolume::DeepCopyTo(const SLdrFogVolume& from, SLdrFogVolume& to) {
  SLdrFogDynamicAttributes::DeepCopyTo(from.mFogDynamicAttributes, to.mFogDynamicAttributes);
  to.x10_ = from.x10_;
  to.mSpline = from.mSpline;
  to.x58_ = from.x58_;
  SLdrFogColorDynamic::DeepCopyTo(from.mFogColorDynamic, to.mFogColorDynamic);
  SLdrFogVolumeTexture::DeepCopyTo(from.mFogVolumeTexture, to.mFogVolumeTexture);
  SLdrFogVolumeFresnel::DeepCopyTo(from.mFogVolumeFresnel, to.mFogVolumeFresnel);
  SLdrFogVolumeFlags::DeepCopyTo(from.mFogVolumeFlags, to.mFogVolumeFlags);
  to.x1c4_ = from.x1c4_;
  to.mRenderTargetScene = from.mRenderTargetScene;
  to.x1cc_ = from.x1cc_;
}

SLdrFogVolume SLdrFogVolume::MakeCopy(const SLdrFogVolume& from) {
  SLdrFogVolume copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFogVolume);
