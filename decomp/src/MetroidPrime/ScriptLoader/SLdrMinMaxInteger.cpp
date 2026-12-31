// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMinMaxInteger.hpp"

SLdrMinMaxInteger::SLdrMinMaxInteger()
: mMin(0)
, mMax(1) {}

SLdrMinMaxInteger::~SLdrMinMaxInteger() {}

void SLdrMinMaxInteger::Load(SLdrMinMaxInteger& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf3924bae:
      to.mMin = in.ReadInt32();
      break;
    case 0xde793678:
      to.mMax = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMinMaxInteger::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMinMaxInteger::DeepCopyTo(const SLdrMinMaxInteger& from, SLdrMinMaxInteger& to) {
  to.mMin = from.mMin;
  to.mMax = from.mMax;
}

SLdrMinMaxInteger SLdrMinMaxInteger::MakeCopy(const SLdrMinMaxInteger& from) {
  SLdrMinMaxInteger copy;
  DeepCopyTo(from, copy);
  return copy;
}
