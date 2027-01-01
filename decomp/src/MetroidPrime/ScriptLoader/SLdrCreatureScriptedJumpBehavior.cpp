// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureScriptedJumpBehavior.hpp"

SLdrCreatureScriptedJumpBehavior::SLdrCreatureScriptedJumpBehavior()
: x8_(1e+01f)
, xc_(0) {}

SLdrCreatureScriptedJumpBehavior::~SLdrCreatureScriptedJumpBehavior() {}

void SLdrCreatureScriptedJumpBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureScriptedJumpBehavior::Load(SLdrCreatureScriptedJumpBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x936fd352:
      to.x8_ = in.ReadReal32();
      break;
    case 0xefb66256:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureScriptedJumpBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreatureScriptedJumpBehavior::DeepCopyTo(const SLdrCreatureScriptedJumpBehavior& from, SLdrCreatureScriptedJumpBehavior& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrCreatureScriptedJumpBehavior SLdrCreatureScriptedJumpBehavior::MakeCopy(const SLdrCreatureScriptedJumpBehavior& from) {
  SLdrCreatureScriptedJumpBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureScriptedJumpBehavior);
