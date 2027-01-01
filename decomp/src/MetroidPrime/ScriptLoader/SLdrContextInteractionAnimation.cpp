// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrContextInteractionAnimation.hpp"

SLdrContextInteractionAnimation::SLdrContextInteractionAnimation()
: x0_(rstl::string_l("")) {}

SLdrContextInteractionAnimation::~SLdrContextInteractionAnimation() {}

void SLdrContextInteractionAnimation::Load(SLdrContextInteractionAnimation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xff05beb6:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrContextInteractionAnimation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrContextInteractionAnimation::DeepCopyTo(const SLdrContextInteractionAnimation& from, SLdrContextInteractionAnimation& to) {
  to.x0_ = from.x0_;
}

SLdrContextInteractionAnimation SLdrContextInteractionAnimation::MakeCopy(const SLdrContextInteractionAnimation& from) {
  SLdrContextInteractionAnimation copy;
  DeepCopyTo(from, copy);
  return copy;
}
