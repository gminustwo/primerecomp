// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureSecondaryAnimation.hpp"

SLdrCreatureSecondaryAnimation::SLdrCreatureSecondaryAnimation()
: x8_(CObjectId::Invalid())
, x18_(rstl::string_l("[SEC]")) {}

SLdrCreatureSecondaryAnimation::~SLdrCreatureSecondaryAnimation() {}

void SLdrCreatureSecondaryAnimation::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureSecondaryAnimation::Load(SLdrCreatureSecondaryAnimation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcc55f5a4:
      to.x8_ = CObjectId(in);
      break;
    case 0x253cf179:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureSecondaryAnimation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureSecondaryAnimation::DeepCopyTo(const SLdrCreatureSecondaryAnimation& from, SLdrCreatureSecondaryAnimation& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
}

SLdrCreatureSecondaryAnimation SLdrCreatureSecondaryAnimation::MakeCopy(const SLdrCreatureSecondaryAnimation& from) {
  SLdrCreatureSecondaryAnimation copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureSecondaryAnimation);
