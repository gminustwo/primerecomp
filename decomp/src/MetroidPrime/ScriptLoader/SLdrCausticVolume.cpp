// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCausticVolume.hpp"

SLdrCausticVolume::SLdrCausticVolume()
: x8_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x18_(CObjectId::Invalid())
, x48_(CVector3f(0.0f, 0.0f, 0.0f))
, x54_(0)
, x58_(0) {}

SLdrCausticVolume::~SLdrCausticVolume() {}

void SLdrCausticVolume::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCausticVolume::Load(SLdrCausticVolume& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdcbd9e01:
      to.x8_ = CColor4f(in);
      break;
    case 0x008b5704:
      to.x18_ = CObjectId(in);
      break;
    case 0xb12455d2:
      SLdrCausticVolumeAttenuation::Load(to.mCausticVolumeAttenuation, in, context);
      break;
    case 0x71df6a2e:
      SLdrWaterDirection::Load(to.mWaterDirection, in, context);
      break;
    case 0xaaf86aa3:
      to.x48_ = CVector3f(in);
      break;
    case 0x234e49aa:
      to.x54_ = in.ReadUint32();
      break;
    case 0x906729ae:
      to.x58_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCausticVolume::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb12455d2:
      size += SLdrCausticVolumeAttenuation::CalculateAllocatedMemorySize(in);
      break;
    case 0x71df6a2e:
      size += SLdrWaterDirection::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCausticVolume::DeepCopyTo(const SLdrCausticVolume& from, SLdrCausticVolume& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  SLdrCausticVolumeAttenuation::DeepCopyTo(from.mCausticVolumeAttenuation, to.mCausticVolumeAttenuation);
  SLdrWaterDirection::DeepCopyTo(from.mWaterDirection, to.mWaterDirection);
  to.x48_ = from.x48_;
  to.x54_ = from.x54_;
  to.x58_ = from.x58_;
}

SLdrCausticVolume SLdrCausticVolume::MakeCopy(const SLdrCausticVolume& from) {
  SLdrCausticVolume copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCausticVolume);
