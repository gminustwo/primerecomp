// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCounter.hpp"

SLdrCounter::SLdrCounter()
: x8_(0)
, xc_(4)
, mCounterBoundsBehavior(ELdrCounterBoundsBehavior(0)) {}

SLdrCounter::~SLdrCounter() {}

void SLdrCounter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCounter::Load(SLdrCounter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc44c38ad:
      to.x8_ = in.ReadInt32();
      break;
    case 0xce73c1a7:
      to.xc_ = in.ReadInt32();
      break;
    case 0x9335598b:
      to.mCounterBoundsBehavior = LdrToEnum_CounterBoundsBehavior(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCounter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCounter::DeepCopyTo(const SLdrCounter& from, SLdrCounter& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.mCounterBoundsBehavior = from.mCounterBoundsBehavior;
}

SLdrCounter SLdrCounter::MakeCopy(const SLdrCounter& from) {
  SLdrCounter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCounter);
