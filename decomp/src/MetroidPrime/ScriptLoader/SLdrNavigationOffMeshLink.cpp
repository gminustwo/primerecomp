// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNavigationOffMeshLink.hpp"

SLdrNavigationOffMeshLink::SLdrNavigationOffMeshLink()
: x14_(1e+02f)
, x18_(2.0f)
, x1c_(0)
, x20_(true) {}

SLdrNavigationOffMeshLink::~SLdrNavigationOffMeshLink() {}

void SLdrNavigationOffMeshLink::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrNavigationOffMeshLink::Load(SLdrNavigationOffMeshLink& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9ff0fbc6:
      SLdrPathFindRegionFlags::Load(to.mPathFindRegionFlags, in, context);
      break;
    case 0x71c4a10e:
      to.x14_ = in.ReadReal32();
      break;
    case 0x1512a41d:
      to.x18_ = in.ReadReal32();
      break;
    case 0xf248b454:
      to.x1c_ = in.ReadUint32();
      break;
    case 0x3ffe359a:
      to.x20_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrNavigationOffMeshLink::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9ff0fbc6:
      size += SLdrPathFindRegionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrNavigationOffMeshLink::DeepCopyTo(const SLdrNavigationOffMeshLink& from, SLdrNavigationOffMeshLink& to) {
  SLdrPathFindRegionFlags::DeepCopyTo(from.mPathFindRegionFlags, to.mPathFindRegionFlags);
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
}

SLdrNavigationOffMeshLink SLdrNavigationOffMeshLink::MakeCopy(const SLdrNavigationOffMeshLink& from) {
  SLdrNavigationOffMeshLink copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrNavigationOffMeshLink);
