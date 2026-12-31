// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionFlags.hpp"

SLdrPathFindRegionFlags::SLdrPathFindRegionFlags()
: x0_(true)
, x1_(false)
, x2_(false)
, x3_(true)
, x4_(false)
, x5_(false)
, x6_(false)
, x7_(false)
, x8_(false) {}

SLdrPathFindRegionFlags::~SLdrPathFindRegionFlags() {}

void SLdrPathFindRegionFlags::Load(SLdrPathFindRegionFlags& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2444383a:
      to.x0_ = in.ReadBool();
      break;
    case 0xe6ba1d2f:
      to.x1_ = in.ReadBool();
      break;
    case 0x1b41087b:
      to.x2_ = in.ReadBool();
      break;
    case 0x4bb68eef:
      to.x3_ = in.ReadBool();
      break;
    case 0xceeac533:
      to.x4_ = in.ReadBool();
      break;
    case 0xf093baa7:
      to.x5_ = in.ReadBool();
      break;
    case 0x157f18e0:
      to.x6_ = in.ReadBool();
      break;
    case 0xe1fc146f:
      to.x7_ = in.ReadBool();
      break;
    case 0xa1da2a20:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPathFindRegionFlags::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPathFindRegionFlags::DeepCopyTo(const SLdrPathFindRegionFlags& from, SLdrPathFindRegionFlags& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
  to.x7_ = from.x7_;
  to.x8_ = from.x8_;
}

SLdrPathFindRegionFlags SLdrPathFindRegionFlags::MakeCopy(const SLdrPathFindRegionFlags& from) {
  SLdrPathFindRegionFlags copy;
  DeepCopyTo(from, copy);
  return copy;
}
