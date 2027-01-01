// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrContextInteractionAnimationData_Simple.hpp"

SLdrContextInteractionAnimationData_Simple::SLdrContextInteractionAnimationData_Simple() {}

SLdrContextInteractionAnimationData_Simple::~SLdrContextInteractionAnimationData_Simple() {}

void SLdrContextInteractionAnimationData_Simple::Load(SLdrContextInteractionAnimationData_Simple& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x710a9e16:
      SLdrContextInteractionAnimation::Load(to.x0_, in, context);
      break;
    case 0x71b1518a:
      SLdrContextInteractionAnimation::Load(to.x18_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrContextInteractionAnimationData_Simple::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x710a9e16:
      size += SLdrContextInteractionAnimation::CalculateAllocatedMemorySize(in);
      break;
    case 0x71b1518a:
      size += SLdrContextInteractionAnimation::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrContextInteractionAnimationData_Simple::DeepCopyTo(const SLdrContextInteractionAnimationData_Simple& from, SLdrContextInteractionAnimationData_Simple& to) {
  SLdrContextInteractionAnimation::DeepCopyTo(from.x0_, to.x0_);
  SLdrContextInteractionAnimation::DeepCopyTo(from.x18_, to.x18_);
}

SLdrContextInteractionAnimationData_Simple SLdrContextInteractionAnimationData_Simple::MakeCopy(const SLdrContextInteractionAnimationData_Simple& from) {
  SLdrContextInteractionAnimationData_Simple copy;
  DeepCopyTo(from, copy);
  return copy;
}
