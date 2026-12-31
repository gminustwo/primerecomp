// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightingSetFlags.hpp"

SLdrLightingSetFlags::SLdrLightingSetFlags()
: x0_(true)
, x1_(false)
, x2_(false)
, x3_(false)
, x4_(false)
, x5_(false)
, x6_(false)
, x7_(false)
, x8_(false)
, x9_(false)
, xa_(false)
, xb_(false) {}

SLdrLightingSetFlags::~SLdrLightingSetFlags() {}

void SLdrLightingSetFlags::Load(SLdrLightingSetFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcf609098:
      to.x0_ = in.ReadBool();
      break;
    case 0xc3cf8f5d:
      to.x1_ = in.ReadBool();
      break;
    case 0x726ebe43:
      to.x2_ = in.ReadBool();
      break;
    case 0x98edf42b:
      to.x3_ = in.ReadBool();
      break;
    case 0x5d40cc5d:
      to.x4_ = in.ReadBool();
      break;
    case 0x76868523:
      to.x5_ = in.ReadBool();
      break;
    case 0x00a5ff49:
      to.x6_ = in.ReadBool();
      break;
    case 0xf77c3860:
      to.x7_ = in.ReadBool();
      break;
    case 0xc81f7aef:
      to.x8_ = in.ReadBool();
      break;
    case 0xa7652231:
      to.x9_ = in.ReadBool();
      break;
    case 0x722b4657:
      to.xa_ = in.ReadBool();
      break;
    case 0x1f9691cb:
      to.xb_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightingSetFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightingSetFlags::DeepCopyTo(const SLdrLightingSetFlags& from, SLdrLightingSetFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
  to.x7_ = from.x7_;
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
  to.xa_ = from.xa_;
  to.xb_ = from.xb_;
}

SLdrLightingSetFlags SLdrLightingSetFlags::MakeCopy(const SLdrLightingSetFlags& from) {
  SLdrLightingSetFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
