// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCounterMP1.hpp"

SLdrCounterMP1::SLdrCounterMP1()
: mInitial(10)
, mMax(10)
, mAutoReset(false) {}

SLdrCounterMP1::~SLdrCounterMP1() {}

void SLdrCounterMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCounterMP1::Load(SLdrCounterMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdb9caeef:
      to.mInitial = in.ReadInt32();
      break;
    case 0x6c550f6b:
      to.mMax = in.ReadInt32();
      break;
    case 0x3fb658d6:
      to.mAutoReset = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCounterMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCounterMP1::DeepCopyTo(const SLdrCounterMP1& from, SLdrCounterMP1& to) {
  to.mInitial = from.mInitial;
  to.mMax = from.mMax;
  to.mAutoReset = from.mAutoReset;
}

SLdrCounterMP1 SLdrCounterMP1::MakeCopy(const SLdrCounterMP1& from) {
  SLdrCounterMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCounterMP1);
