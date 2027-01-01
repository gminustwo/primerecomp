// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFogVolumeFlags.hpp"

SLdrFogVolumeFlags::SLdrFogVolumeFlags()
: x0_(false)
, x1_(false)
, x2_(false) {}

SLdrFogVolumeFlags::~SLdrFogVolumeFlags() {}

void SLdrFogVolumeFlags::Load(SLdrFogVolumeFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9d4efeb3:
      to.x0_ = in.ReadBool();
      break;
    case 0x9ef644ae:
      to.x1_ = in.ReadBool();
      break;
    case 0x2984765f:
      to.x2_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFogVolumeFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFogVolumeFlags::DeepCopyTo(const SLdrFogVolumeFlags& from, SLdrFogVolumeFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
}

SLdrFogVolumeFlags SLdrFogVolumeFlags::MakeCopy(const SLdrFogVolumeFlags& from) {
  SLdrFogVolumeFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
