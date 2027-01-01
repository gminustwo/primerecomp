// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrARepulsorMP1.hpp"

SLdrARepulsorMP1::SLdrARepulsorMP1()
: mRadius(0.0f) {}

SLdrARepulsorMP1::~SLdrARepulsorMP1() {}

void SLdrARepulsorMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrARepulsorMP1::Load(SLdrARepulsorMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdb6063b2:
      to.mRadius = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrARepulsorMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrARepulsorMP1::DeepCopyTo(const SLdrARepulsorMP1& from, SLdrARepulsorMP1& to) {
  to.mRadius = from.mRadius;
}

SLdrARepulsorMP1 SLdrARepulsorMP1::MakeCopy(const SLdrARepulsorMP1& from) {
  SLdrARepulsorMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrARepulsorMP1);
