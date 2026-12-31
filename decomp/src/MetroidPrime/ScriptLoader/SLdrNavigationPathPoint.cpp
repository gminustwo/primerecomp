// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNavigationPathPoint.hpp"

SLdrNavigationPathPoint::SLdrNavigationPathPoint()
: x14_(1e+01f) {}

SLdrNavigationPathPoint::~SLdrNavigationPathPoint() {}

void SLdrNavigationPathPoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrNavigationPathPoint::Load(SLdrNavigationPathPoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x18e50c2d:
      SLdrPathFindRegionFlags::Load(to.mPathFindRegionFlags, in, context);
      break;
    case 0xd72b9b16:
      to.x14_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrNavigationPathPoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x18e50c2d:
      size += SLdrPathFindRegionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrNavigationPathPoint::DeepCopyTo(const SLdrNavigationPathPoint& from, SLdrNavigationPathPoint& to) {
  SLdrPathFindRegionFlags::DeepCopyTo(from.mPathFindRegionFlags, to.mPathFindRegionFlags);
  to.x14_ = from.x14_;
}

SLdrNavigationPathPoint SLdrNavigationPathPoint::MakeCopy(const SLdrNavigationPathPoint& from) {
  SLdrNavigationPathPoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrNavigationPathPoint);
