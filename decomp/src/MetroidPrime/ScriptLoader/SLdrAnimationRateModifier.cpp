// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimationRateModifier.hpp"

SLdrAnimationRateModifier::SLdrAnimationRateModifier() {}

SLdrAnimationRateModifier::~SLdrAnimationRateModifier() {}

void SLdrAnimationRateModifier::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAnimationRateModifier::Load(SLdrAnimationRateModifier& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x68525d05:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimationRateModifier::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x68525d05:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAnimationRateModifier::DeepCopyTo(const SLdrAnimationRateModifier& from, SLdrAnimationRateModifier& to) {
  to.mSpline = from.mSpline;
}

SLdrAnimationRateModifier SLdrAnimationRateModifier::MakeCopy(const SLdrAnimationRateModifier& from) {
  SLdrAnimationRateModifier copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAnimationRateModifier);
