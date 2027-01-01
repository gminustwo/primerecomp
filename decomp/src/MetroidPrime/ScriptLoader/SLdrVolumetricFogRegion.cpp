// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVolumetricFogRegion.hpp"

SLdrVolumetricFogRegion::SLdrVolumetricFogRegion()
: x8_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, mVolumetricFogRegionMode(ELdrVolumetricFogRegionMode(0))
, x1c_(2.5e+02f)
, x20_(0.01f)
, x24_(-1.0f)
, x28_(-1.0f)
, x2c_(2.0f)
, mVolumetricFogFluidVisibility(ELdrVolumetricFogFluidVisibility(0)) {}

SLdrVolumetricFogRegion::~SLdrVolumetricFogRegion() {}

void SLdrVolumetricFogRegion::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrVolumetricFogRegion::Load(SLdrVolumetricFogRegion& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc35e3f33:
      to.x8_ = CColor4f(in);
      break;
    case 0xd4aa2ccb:
      to.mVolumetricFogRegionMode = LdrToEnum_VolumetricFogRegionMode(in);
      break;
    case 0xbaf7ac02:
      to.x1c_ = in.ReadReal32();
      break;
    case 0xd1fc0ce8:
      to.x20_ = in.ReadReal32();
      break;
    case 0x41dcfe38:
      to.x24_ = in.ReadReal32();
      break;
    case 0x1c44e1d4:
      to.x28_ = in.ReadReal32();
      break;
    case 0x46b11b67:
      to.x2c_ = in.ReadReal32();
      break;
    case 0x5eab5677:
      to.mVolumetricFogFluidVisibility = LdrToEnum_VolumetricFogFluidVisibility(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVolumetricFogRegion::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrVolumetricFogRegion::DeepCopyTo(const SLdrVolumetricFogRegion& from, SLdrVolumetricFogRegion& to) {
  to.x8_ = from.x8_;
  to.mVolumetricFogRegionMode = from.mVolumetricFogRegionMode;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.mVolumetricFogFluidVisibility = from.mVolumetricFogFluidVisibility;
}

SLdrVolumetricFogRegion SLdrVolumetricFogRegion::MakeCopy(const SLdrVolumetricFogRegion& from) {
  SLdrVolumetricFogRegion copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrVolumetricFogRegion);
