// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnchorPoint.hpp"

SLdrAnchorPoint::SLdrAnchorPoint()
: x8_(CVector3f(5.0f, 2.5f, 5.0f))
, x14_(CVector3f(0.0f, 0.0f, 0.0f)) {}

SLdrAnchorPoint::~SLdrAnchorPoint() {}

void SLdrAnchorPoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnchorPoint::Load(SLdrAnchorPoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x277d9a58:
      to.x8_ = CVector3f(in);
      break;
    case 0x7e031524:
      to.x14_ = CVector3f(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnchorPoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAnchorPoint::DeepCopyTo(const SLdrAnchorPoint& from, SLdrAnchorPoint& to) {
  to.x8_ = from.x8_;
  to.x14_ = from.x14_;
}

SLdrAnchorPoint SLdrAnchorPoint::MakeCopy(const SLdrAnchorPoint& from) {
  SLdrAnchorPoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnchorPoint);
