// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSpiderBallWaypointMP1.hpp"

SLdrSpiderBallWaypointMP1::SLdrSpiderBallWaypointMP1()
: x8_(0) {}

SLdrSpiderBallWaypointMP1::~SLdrSpiderBallWaypointMP1() {}

void SLdrSpiderBallWaypointMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSpiderBallWaypointMP1::Load(SLdrSpiderBallWaypointMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xce330915:
      to.x8_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSpiderBallWaypointMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSpiderBallWaypointMP1::DeepCopyTo(const SLdrSpiderBallWaypointMP1& from, SLdrSpiderBallWaypointMP1& to) {
  to.x8_ = from.x8_;
}

SLdrSpiderBallWaypointMP1 SLdrSpiderBallWaypointMP1::MakeCopy(const SLdrSpiderBallWaypointMP1& from) {
  SLdrSpiderBallWaypointMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSpiderBallWaypointMP1);
