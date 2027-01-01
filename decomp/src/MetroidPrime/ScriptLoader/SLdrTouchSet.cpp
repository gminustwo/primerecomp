// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTouchSet.hpp"

SLdrTouchSet::SLdrTouchSet() {}

SLdrTouchSet::~SLdrTouchSet() {}

void SLdrTouchSet::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTouchSet::Load(SLdrTouchSet& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2eec5345:
      SLdrCommonTouchData::Load(to.mCommonTouchData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTouchSet::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2eec5345:
      size += SLdrCommonTouchData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTouchSet::DeepCopyTo(const SLdrTouchSet& from, SLdrTouchSet& to) {
  SLdrCommonTouchData::DeepCopyTo(from.mCommonTouchData, to.mCommonTouchData);
}

SLdrTouchSet SLdrTouchSet::MakeCopy(const SLdrTouchSet& from) {
  SLdrTouchSet copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTouchSet);
