// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaypoint.hpp"

SLdrWaypoint::SLdrWaypoint()
: x8_(-1.0f)
, xc_(0.01f) {}

SLdrWaypoint::~SLdrWaypoint() {}

void SLdrWaypoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrWaypoint::Load(SLdrWaypoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf6a98696:
      to.x8_ = in.ReadReal32();
      break;
    case 0xfb93eb98:
      to.xc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaypoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaypoint::DeepCopyTo(const SLdrWaypoint& from, SLdrWaypoint& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrWaypoint SLdrWaypoint::MakeCopy(const SLdrWaypoint& from) {
  SLdrWaypoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrWaypoint);
