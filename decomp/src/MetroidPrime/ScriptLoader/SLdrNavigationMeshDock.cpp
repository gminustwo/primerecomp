// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNavigationMeshDock.hpp"

SLdrNavigationMeshDock::SLdrNavigationMeshDock()
: x14_(5.0f)
, x18_(5.0f)
, x1c_(5.0f)
, x20_(false)
, x21_(false) {}

SLdrNavigationMeshDock::~SLdrNavigationMeshDock() {}

void SLdrNavigationMeshDock::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrNavigationMeshDock::Load(SLdrNavigationMeshDock& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xddded765:
      SLdrPathFindRegionFlags::Load(to.mPathFindRegionFlags, in, context);
      break;
    case 0xa16d9cd5:
      to.x14_ = in.ReadReal32();
      break;
    case 0x6e324906:
      to.x18_ = in.ReadReal32();
      break;
    case 0xbc41a7ae:
      to.x1c_ = in.ReadReal32();
      break;
    case 0xd0ce8d1e:
      to.x20_ = in.ReadBool();
      break;
    case 0x57695693:
      to.x21_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrNavigationMeshDock::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xddded765:
      size += SLdrPathFindRegionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrNavigationMeshDock::DeepCopyTo(const SLdrNavigationMeshDock& from, SLdrNavigationMeshDock& to) {
  SLdrPathFindRegionFlags::DeepCopyTo(from.mPathFindRegionFlags, to.mPathFindRegionFlags);
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x21_ = from.x21_;
}

SLdrNavigationMeshDock SLdrNavigationMeshDock::MakeCopy(const SLdrNavigationMeshDock& from) {
  SLdrNavigationMeshDock copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrNavigationMeshDock);
