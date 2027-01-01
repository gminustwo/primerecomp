// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionTokenSet.hpp"

SLdrCreatureActionTokenSet::SLdrCreatureActionTokenSet()
: x10_(1) {}

SLdrCreatureActionTokenSet::~SLdrCreatureActionTokenSet() {}

void SLdrCreatureActionTokenSet::Load(SLdrCreatureActionTokenSet& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1bb4d7f9:
      SLdrCreatureActionToken::Load(to.mCreatureActionToken, in, context);
      break;
    case 0xd18a65f7:
      to.x10_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionTokenSet::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1bb4d7f9:
      size += SLdrCreatureActionToken::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionTokenSet::DeepCopyTo(const SLdrCreatureActionTokenSet& from, SLdrCreatureActionTokenSet& to) {
  SLdrCreatureActionToken::DeepCopyTo(from.mCreatureActionToken, to.mCreatureActionToken);
  to.x10_ = from.x10_;
}

SLdrCreatureActionTokenSet SLdrCreatureActionTokenSet::MakeCopy(const SLdrCreatureActionTokenSet& from) {
  SLdrCreatureActionTokenSet copy;
  DeepCopyTo(from, copy);
  return copy;
}
