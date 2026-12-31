// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightFlags.hpp"

SLdrLightFlags::SLdrLightFlags()
: x0_(false)
, x1_(false)
, x2_(false)
, x3_(false)
, x4_(false) {}

SLdrLightFlags::~SLdrLightFlags() {}

void SLdrLightFlags::Load(SLdrLightFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa103d675:
      to.x0_ = in.ReadBool();
      break;
    case 0x56608a5c:
      to.x1_ = in.ReadBool();
      break;
    case 0xeeb94af2:
      to.x2_ = in.ReadBool();
      break;
    case 0x67241f0c:
      to.x3_ = in.ReadBool();
      break;
    case 0x3f1e6850:
      to.x4_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightFlags::DeepCopyTo(const SLdrLightFlags& from, SLdrLightFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
}

SLdrLightFlags SLdrLightFlags::MakeCopy(const SLdrLightFlags& from) {
  SLdrLightFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
