// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAIPostOwner.hpp"

SLdrAIPostOwner::SLdrAIPostOwner() {}

SLdrAIPostOwner::~SLdrAIPostOwner() {}

void SLdrAIPostOwner::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAIPostOwner::Load(SLdrAIPostOwner& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrAIPostOwner::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAIPostOwner::DeepCopyTo(const SLdrAIPostOwner& from, SLdrAIPostOwner& to) {
}

SLdrAIPostOwner SLdrAIPostOwner::MakeCopy(const SLdrAIPostOwner& from) {
  SLdrAIPostOwner copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAIPostOwner);
