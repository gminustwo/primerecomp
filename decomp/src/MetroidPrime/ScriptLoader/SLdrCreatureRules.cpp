// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureRules.hpp"

SLdrCreatureRules::SLdrCreatureRules()
: x8_(0.1f)
, xc_(10) {}

SLdrCreatureRules::~SLdrCreatureRules() {}

void SLdrCreatureRules::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureRules::Load(SLdrCreatureRules& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa76b8e29:
      to.x8_ = in.ReadReal32();
      break;
    case 0x701eb74a:
      to.xc_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureRules::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureRules::DeepCopyTo(const SLdrCreatureRules& from, SLdrCreatureRules& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrCreatureRules SLdrCreatureRules::MakeCopy(const SLdrCreatureRules& from) {
  SLdrCreatureRules copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureRules);
