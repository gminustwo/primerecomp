// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFogVolumeTexture.hpp"

SLdrFogVolumeTexture::SLdrFogVolumeTexture()
: x4_(CVector3f(1.0f, 1.0f, -1.0f))
, x10_(CVector3f(0.0f, 0.0f, 0.0f))
, x1c_(CObjectId::Invalid()) {}

SLdrFogVolumeTexture::~SLdrFogVolumeTexture() {}

void SLdrFogVolumeTexture::Load(SLdrFogVolumeTexture& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5f969fd8:
      SLdrFogVolumeTileOptions::Load(to.mFogVolumeTileOptions, in, context);
      break;
    case 0xed8a322f:
      to.x4_ = CVector3f(in);
      break;
    case 0xe94f91ad:
      to.x10_ = CVector3f(in);
      break;
    case 0x018a6145:
      to.x1c_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFogVolumeTexture::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5f969fd8:
      size += SLdrFogVolumeTileOptions::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFogVolumeTexture::DeepCopyTo(const SLdrFogVolumeTexture& from, SLdrFogVolumeTexture& to) {
  SLdrFogVolumeTileOptions::DeepCopyTo(from.mFogVolumeTileOptions, to.mFogVolumeTileOptions);
  to.x4_ = from.x4_;
  to.x10_ = from.x10_;
  to.x1c_ = from.x1c_;
}

SLdrFogVolumeTexture SLdrFogVolumeTexture::MakeCopy(const SLdrFogVolumeTexture& from) {
  SLdrFogVolumeTexture copy;
  DeepCopyTo(from, copy);
  return copy;
}
