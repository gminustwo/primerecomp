// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureContextInteractionBehavior.hpp"

SLdrCreatureContextInteractionBehavior::SLdrCreatureContextInteractionBehavior()
: x8_(rstl::string_l(""))
, x20_(rstl::string_l("ContextInteraction"))
, x38_(15.0f)
, x3c_(3.6e+02f) {}

SLdrCreatureContextInteractionBehavior::~SLdrCreatureContextInteractionBehavior() {}

void SLdrCreatureContextInteractionBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureContextInteractionBehavior::Load(SLdrCreatureContextInteractionBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x436bfd8a:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x020779ca:
      to.x20_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x608829d3:
      to.x38_ = in.ReadReal32();
      break;
    case 0x7da3f921:
      to.x3c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureContextInteractionBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureContextInteractionBehavior::DeepCopyTo(const SLdrCreatureContextInteractionBehavior& from, SLdrCreatureContextInteractionBehavior& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x20_, to.x20_);
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
}

SLdrCreatureContextInteractionBehavior SLdrCreatureContextInteractionBehavior::MakeCopy(const SLdrCreatureContextInteractionBehavior& from) {
  SLdrCreatureContextInteractionBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureContextInteractionBehavior);
