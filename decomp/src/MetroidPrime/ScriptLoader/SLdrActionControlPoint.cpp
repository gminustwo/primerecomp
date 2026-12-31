// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActionControlPoint.hpp"

SLdrActionControlPoint::SLdrActionControlPoint()
: x8_(CStringCRC32(0xffffffff, "")) {}

SLdrActionControlPoint::~SLdrActionControlPoint() {}

void SLdrActionControlPoint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrActionControlPoint::Load(SLdrActionControlPoint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2a7f668d:
      to.x8_.FromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActionControlPoint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrActionControlPoint::DeepCopyTo(const SLdrActionControlPoint& from, SLdrActionControlPoint& to) {
  to.x8_ = from.x8_;
}

SLdrActionControlPoint SLdrActionControlPoint::MakeCopy(const SLdrActionControlPoint& from) {
  SLdrActionControlPoint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrActionControlPoint);
