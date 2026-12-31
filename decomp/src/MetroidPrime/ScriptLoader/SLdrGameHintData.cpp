// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameHintData.hpp"

SLdrGameHintData::SLdrGameHintData()
: mPriority(50) {}

SLdrGameHintData::~SLdrGameHintData() {}

void SLdrGameHintData::Load(SLdrGameHintData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8ab8fd40:
      to.mPriority = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameHintData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameHintData::DeepCopyTo(const SLdrGameHintData& from, SLdrGameHintData& to) {
  to.mPriority = from.mPriority;
}

SLdrGameHintData SLdrGameHintData::MakeCopy(const SLdrGameHintData& from) {
  SLdrGameHintData copy;
  DeepCopyTo(from, copy);
  return copy;
}
