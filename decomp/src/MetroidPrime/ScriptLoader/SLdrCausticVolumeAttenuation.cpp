// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCausticVolumeAttenuation.hpp"

SLdrCausticVolumeAttenuation::SLdrCausticVolumeAttenuation()
: x0_(1.0f)
, x4_(1.0f)
, x8_(1.0f)
, xc_(1.0f)
, x10_(1.0f)
, x14_(1.0f) {}

SLdrCausticVolumeAttenuation::~SLdrCausticVolumeAttenuation() {}

void SLdrCausticVolumeAttenuation::Load(SLdrCausticVolumeAttenuation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x22b46295:
      to.x0_ = in.ReadReal32();
      break;
    case 0x939658e9:
      to.x4_ = in.ReadReal32();
      break;
    case 0x64e91476:
      to.x8_ = in.ReadReal32();
      break;
    case 0xe7d80195:
      to.xc_ = in.ReadReal32();
      break;
    case 0xfd0daeaf:
      to.x10_ = in.ReadReal32();
      break;
    case 0x1b475d04:
      to.x14_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCausticVolumeAttenuation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCausticVolumeAttenuation::DeepCopyTo(const SLdrCausticVolumeAttenuation& from, SLdrCausticVolumeAttenuation& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
}

SLdrCausticVolumeAttenuation SLdrCausticVolumeAttenuation::MakeCopy(const SLdrCausticVolumeAttenuation& from) {
  SLdrCausticVolumeAttenuation copy;
  DeepCopyTo(from, copy);
  return copy;
}
