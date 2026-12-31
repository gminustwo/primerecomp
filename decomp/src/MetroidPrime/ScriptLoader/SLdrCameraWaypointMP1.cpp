// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraWaypointMP1.hpp"

SLdrCameraWaypointMP1::SLdrCameraWaypointMP1()
: mHfov(6e+01f)
, xc_(0) {}

SLdrCameraWaypointMP1::~SLdrCameraWaypointMP1() {}

void SLdrCameraWaypointMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraWaypointMP1::Load(SLdrCameraWaypointMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3b77d152:
      to.mHfov = in.ReadReal32();
      break;
    case 0xbcd6b78f:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraWaypointMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraWaypointMP1::DeepCopyTo(const SLdrCameraWaypointMP1& from, SLdrCameraWaypointMP1& to) {
  to.mHfov = from.mHfov;
  to.xc_ = from.xc_;
}

SLdrCameraWaypointMP1 SLdrCameraWaypointMP1::MakeCopy(const SLdrCameraWaypointMP1& from) {
  SLdrCameraWaypointMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraWaypointMP1);
