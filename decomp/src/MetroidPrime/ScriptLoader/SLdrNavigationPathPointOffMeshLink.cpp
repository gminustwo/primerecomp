// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNavigationPathPointOffMeshLink.hpp"

SLdrNavigationPathPointOffMeshLink::SLdrNavigationPathPointOffMeshLink()
: x14_(1e+01f) {}

SLdrNavigationPathPointOffMeshLink::~SLdrNavigationPathPointOffMeshLink() {}

void SLdrNavigationPathPointOffMeshLink::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrNavigationPathPointOffMeshLink::Load(SLdrNavigationPathPointOffMeshLink& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1dd5c5e8:
      SLdrPathFindRegionFlags::Load(to.mPathFindRegionFlags, in, context);
      break;
    case 0x68b4331b:
      to.x14_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrNavigationPathPointOffMeshLink::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1dd5c5e8:
      size += SLdrPathFindRegionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrNavigationPathPointOffMeshLink::DeepCopyTo(const SLdrNavigationPathPointOffMeshLink& from, SLdrNavigationPathPointOffMeshLink& to) {
  SLdrPathFindRegionFlags::DeepCopyTo(from.mPathFindRegionFlags, to.mPathFindRegionFlags);
  to.x14_ = from.x14_;
}

SLdrNavigationPathPointOffMeshLink SLdrNavigationPathPointOffMeshLink::MakeCopy(const SLdrNavigationPathPointOffMeshLink& from) {
  SLdrNavigationPathPointOffMeshLink copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrNavigationPathPointOffMeshLink);
