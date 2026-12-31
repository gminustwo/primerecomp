// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"

SLdrCollisionFilters::SLdrCollisionFilters()
: x0_(false)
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
, xb_(false)
, xc_(false)
, xd_(false)
, xe_(false)
, xf_(false)
, x10_(false)
, x11_(false)
, x12_(false)
, x13_(false)
, x14_(false)
, x15_(false) {}

SLdrCollisionFilters::~SLdrCollisionFilters() {}

void SLdrCollisionFilters::Load(SLdrCollisionFilters& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc655987f:
      to.x0_ = in.ReadBool();
      break;
    case 0x843169ff:
      to.x1_ = in.ReadBool();
      break;
    case 0xd8a62b62:
      to.x2_ = in.ReadBool();
      break;
    case 0xd96c0a19:
      to.x3_ = in.ReadBool();
      break;
    case 0x6b51c902:
      to.x4_ = in.ReadBool();
      break;
    case 0x43fdbc52:
      to.x5_ = in.ReadBool();
      break;
    case 0xcf701825:
      to.x6_ = in.ReadBool();
      break;
    case 0xe71fe3c6:
      to.x7_ = in.ReadBool();
      break;
    case 0x335c9cd5:
      to.x8_ = in.ReadBool();
      break;
    case 0x60b1742b:
      to.x9_ = in.ReadBool();
      break;
    case 0xe3837b17:
      to.xa_ = in.ReadBool();
      break;
    case 0x064e76da:
      to.xb_ = in.ReadBool();
      break;
    case 0x1bd7884d:
      to.xc_ = in.ReadBool();
      break;
    case 0x0f506f07:
      to.xd_ = in.ReadBool();
      break;
    case 0xb9280e86:
      to.xe_ = in.ReadBool();
      break;
    case 0x17b07e16:
      to.xf_ = in.ReadBool();
      break;
    case 0x09cb4984:
      to.x10_ = in.ReadBool();
      break;
    case 0x7a7861d7:
      to.x11_ = in.ReadBool();
      break;
    case 0xf893d3c7:
      to.x12_ = in.ReadBool();
      break;
    case 0x95138261:
      to.x13_ = in.ReadBool();
      break;
    case 0xcadd0931:
      to.x14_ = in.ReadBool();
      break;
    case 0x2ee89d0b:
      to.x15_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionFilters::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCollisionFilters::DeepCopyTo(const SLdrCollisionFilters& from, SLdrCollisionFilters& to) {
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
  to.xc_ = from.xc_;
  to.xd_ = from.xd_;
  to.xe_ = from.xe_;
  to.xf_ = from.xf_;
  to.x10_ = from.x10_;
  to.x11_ = from.x11_;
  to.x12_ = from.x12_;
  to.x13_ = from.x13_;
  to.x14_ = from.x14_;
  to.x15_ = from.x15_;
}

SLdrCollisionFilters SLdrCollisionFilters::MakeCopy(const SLdrCollisionFilters& from) {
  SLdrCollisionFilters copy;
  DeepCopyTo(from, copy);
  return copy;
}
