// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNavigationAreaLink.hpp"

SLdrNavigationAreaLink::SLdrNavigationAreaLink()
: x14_(CStringCRC32(0xffffffff, ""))
, x18_(5.0f)
, x1c_(5.0f)
, x20_(5.0f)
, x24_(0.25f)
, x28_(1e+01f)
, x2c_(6.0f)
, x30_(false)
, x31_(false)
, x32_(true)
, x33_(false)
, x34_(false) {}

SLdrNavigationAreaLink::~SLdrNavigationAreaLink() {}

void SLdrNavigationAreaLink::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrNavigationAreaLink::Load(SLdrNavigationAreaLink& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb8d3140f:
      SLdrPathFindRegionFlags::Load(to.mPathFindRegionFlags, in, context);
      break;
    case 0x2edeefda:
      to.x14_.FromStream(in);
      break;
    case 0xcb1642de:
      to.x18_ = in.ReadReal32();
      break;
    case 0x2b710823:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x7993332b:
      to.x20_ = in.ReadReal32();
      break;
    case 0x658cdd23:
      to.x24_ = in.ReadReal32();
      break;
    case 0xa48bb901:
      to.x28_ = in.ReadReal32();
      break;
    case 0xe34e91ee:
      to.x2c_ = in.ReadReal32();
      break;
    case 0xa0f2c49e:
      to.x30_ = in.ReadBool();
      break;
    case 0x88f40829:
      to.x31_ = in.ReadBool();
      break;
    case 0xe5f56f04:
      to.x32_ = in.ReadBool();
      break;
    case 0x1401d4fd:
      to.x33_ = in.ReadBool();
      break;
    case 0xab1cfb50:
      to.x34_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrNavigationAreaLink::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb8d3140f:
      size += SLdrPathFindRegionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrNavigationAreaLink::DeepCopyTo(const SLdrNavigationAreaLink& from, SLdrNavigationAreaLink& to) {
  SLdrPathFindRegionFlags::DeepCopyTo(from.mPathFindRegionFlags, to.mPathFindRegionFlags);
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x31_ = from.x31_;
  to.x32_ = from.x32_;
  to.x33_ = from.x33_;
  to.x34_ = from.x34_;
}

SLdrNavigationAreaLink SLdrNavigationAreaLink::MakeCopy(const SLdrNavigationAreaLink& from) {
  SLdrNavigationAreaLink copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrNavigationAreaLink);
