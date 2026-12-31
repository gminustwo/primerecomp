// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

SLdrMinMaxDouble::SLdrMinMaxDouble()
: mMin(0.0f)
, mMax(0.0f) {}

SLdrMinMaxDouble::~SLdrMinMaxDouble() {}

void SLdrMinMaxDouble::Load(SLdrMinMaxDouble& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdc3a1851:
      to.mMin = in.ReadReal32();
      break;
    case 0x5db27c90:
      to.mMax = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMinMaxDouble::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMinMaxDouble::DeepCopyTo(const SLdrMinMaxDouble& from, SLdrMinMaxDouble& to) {
  to.mMin = from.mMin;
  to.mMax = from.mMax;
}

SLdrMinMaxDouble SLdrMinMaxDouble::MakeCopy(const SLdrMinMaxDouble& from) {
  SLdrMinMaxDouble copy;
  DeepCopyTo(from, copy);
  return copy;
}
