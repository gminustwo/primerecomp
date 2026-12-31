// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimationMountRider.hpp"

SLdrAnimationMountRider::SLdrAnimationMountRider() {}

SLdrAnimationMountRider::~SLdrAnimationMountRider() {}

void SLdrAnimationMountRider::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnimationMountRider::Load(SLdrAnimationMountRider& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrAnimationMountRider::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAnimationMountRider::DeepCopyTo(const SLdrAnimationMountRider& from, SLdrAnimationMountRider& to) {
}

SLdrAnimationMountRider SLdrAnimationMountRider::MakeCopy(const SLdrAnimationMountRider& from) {
  SLdrAnimationMountRider copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnimationMountRider);
