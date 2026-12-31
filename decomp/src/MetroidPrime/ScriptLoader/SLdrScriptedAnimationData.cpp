// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedAnimationData.hpp"

SLdrScriptedAnimationData::SLdrScriptedAnimationData()
: x8_(1) {}

SLdrScriptedAnimationData::~SLdrScriptedAnimationData() {}

void SLdrScriptedAnimationData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrScriptedAnimationData::Load(SLdrScriptedAnimationData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd1c08c67:
      to.x8_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedAnimationData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptedAnimationData::DeepCopyTo(const SLdrScriptedAnimationData& from, SLdrScriptedAnimationData& to) {
  to.x8_ = from.x8_;
}

SLdrScriptedAnimationData SLdrScriptedAnimationData::MakeCopy(const SLdrScriptedAnimationData& from) {
  SLdrScriptedAnimationData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrScriptedAnimationData);
