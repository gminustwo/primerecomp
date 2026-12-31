// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrColorGrade.hpp"

SLdrColorGrade::SLdrColorGrade()
: x8_(CObjectId::Invalid()) {}

SLdrColorGrade::~SLdrColorGrade() {}

void SLdrColorGrade::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrColorGrade::Load(SLdrColorGrade& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x59a7df11:
      to.x8_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrColorGrade::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrColorGrade::DeepCopyTo(const SLdrColorGrade& from, SLdrColorGrade& to) {
  to.x8_ = from.x8_;
}

SLdrColorGrade SLdrColorGrade::MakeCopy(const SLdrColorGrade& from) {
  SLdrColorGrade copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrColorGrade);
