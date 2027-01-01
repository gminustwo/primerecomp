// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBGMHint.hpp"

SLdrBGMHint::SLdrBGMHint() {}

SLdrBGMHint::~SLdrBGMHint() {}

void SLdrBGMHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrBGMHint::Load(SLdrBGMHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc800c801:
      SLdrGameHintData::Load(to.mGameHintData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBGMHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc800c801:
      size += SLdrGameHintData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrBGMHint::DeepCopyTo(const SLdrBGMHint& from, SLdrBGMHint& to) {
  SLdrGameHintData::DeepCopyTo(from.mGameHintData, to.mGameHintData);
}

SLdrBGMHint SLdrBGMHint::MakeCopy(const SLdrBGMHint& from) {
  SLdrBGMHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrBGMHint);
