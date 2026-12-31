// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLavaRenderVolume.hpp"

SLdrLavaRenderVolume::SLdrLavaRenderVolume()
: x8_(CObjectId::Invalid())
, x50_(0.1f)
, x54_(1e+01f)
, x58_(0.5f)
, x5c_(8.0f)
, x60_(1e+01f)
, x64_(2.0f)
, x68_(2.0f)
, x6c_(0.65f) {}

SLdrLavaRenderVolume::~SLdrLavaRenderVolume() {}

void SLdrLavaRenderVolume::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrLavaRenderVolume::Load(SLdrLavaRenderVolume& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcaf8e8c3:
      to.x8_ = CObjectId(in);
      break;
    case 0xeee67cd7:
      SLdrFluidSurfaceSimParams::Load(to.mFluidSurfaceSimParams, in, context);
      break;
    case 0x82330004:
      to.x50_ = in.ReadReal32();
      break;
    case 0x4b27a58d:
      to.x54_ = in.ReadReal32();
      break;
    case 0x8dce5669:
      to.x58_ = in.ReadReal32();
      break;
    case 0x30a47f17:
      to.x5c_ = in.ReadReal32();
      break;
    case 0x4ec7028f:
      to.x60_ = in.ReadReal32();
      break;
    case 0x36062e0f:
      to.x64_ = in.ReadReal32();
      break;
    case 0xfb6e9dc6:
      to.x68_ = in.ReadReal32();
      break;
    case 0xe7993ff7:
      to.x6c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLavaRenderVolume::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xeee67cd7:
      size += SLdrFluidSurfaceSimParams::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLavaRenderVolume::DeepCopyTo(const SLdrLavaRenderVolume& from, SLdrLavaRenderVolume& to) {
  to.x8_ = from.x8_;
  SLdrFluidSurfaceSimParams::DeepCopyTo(from.mFluidSurfaceSimParams, to.mFluidSurfaceSimParams);
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
  to.x5c_ = from.x5c_;
  to.x60_ = from.x60_;
  to.x64_ = from.x64_;
  to.x68_ = from.x68_;
  to.x6c_ = from.x6c_;
}

SLdrLavaRenderVolume SLdrLavaRenderVolume::MakeCopy(const SLdrLavaRenderVolume& from) {
  SLdrLavaRenderVolume copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrLavaRenderVolume);
