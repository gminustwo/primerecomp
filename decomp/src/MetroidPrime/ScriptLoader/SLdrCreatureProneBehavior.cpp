// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureProneBehavior.hpp"

SLdrCreatureProneBehavior::SLdrCreatureProneBehavior()
: x8_(2.0f)
, xc_(2.0f)
, x10_(true)
, x11_(false) {}

SLdrCreatureProneBehavior::~SLdrCreatureProneBehavior() {}

void SLdrCreatureProneBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureProneBehavior::Load(SLdrCreatureProneBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd1181633:
      to.x8_ = in.ReadReal32();
      break;
    case 0x55418c44:
      to.xc_ = in.ReadReal32();
      break;
    case 0x6dcc2b5a:
      to.x10_ = in.ReadBool();
      break;
    case 0x061f7b4a:
      to.x11_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureProneBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureProneBehavior::DeepCopyTo(const SLdrCreatureProneBehavior& from, SLdrCreatureProneBehavior& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x11_ = from.x11_;
}

SLdrCreatureProneBehavior SLdrCreatureProneBehavior::MakeCopy(const SLdrCreatureProneBehavior& from) {
  SLdrCreatureProneBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureProneBehavior);
