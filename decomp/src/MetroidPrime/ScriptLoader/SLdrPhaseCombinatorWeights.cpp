// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhaseCombinatorWeights.hpp"

SLdrPhaseCombinatorWeights::SLdrPhaseCombinatorWeights()
: mWeight(1.0f) {}

SLdrPhaseCombinatorWeights::~SLdrPhaseCombinatorWeights() {}

void SLdrPhaseCombinatorWeights::Load(SLdrPhaseCombinatorWeights& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd22270bb:
      NScriptLoader::LoadValues(to.mTags, in, context);
      break;
    case 0x181ad987:
      to.mWeight = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhaseCombinatorWeights::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd22270bb:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPhaseCombinatorWeights::DeepCopyTo(const SLdrPhaseCombinatorWeights& from, SLdrPhaseCombinatorWeights& to) {
  to.mTags = from.mTags;
  to.mWeight = from.mWeight;
}

SLdrPhaseCombinatorWeights SLdrPhaseCombinatorWeights::MakeCopy(const SLdrPhaseCombinatorWeights& from) {
  SLdrPhaseCombinatorWeights copy;
  DeepCopyTo(from, copy);
  return copy;
}
