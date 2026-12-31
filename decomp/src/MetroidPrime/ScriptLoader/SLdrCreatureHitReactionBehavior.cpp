// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureHitReactionBehavior.hpp"

SLdrCreatureHitReactionBehavior::SLdrCreatureHitReactionBehavior()
: x18_(1.0f)
, x1c_(3)
, mWallCheckDistance(0.0f)
, x24_(1.0f)
, x28_(false) {}

SLdrCreatureHitReactionBehavior::~SLdrCreatureHitReactionBehavior() {}

void SLdrCreatureHitReactionBehavior::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureHitReactionBehavior::Load(SLdrCreatureHitReactionBehavior& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7132af5a:
      to.x8_ = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x7124db85:
      to.x18_ = in.ReadReal32();
      break;
    case 0x4b1264a1:
      to.x1c_ = in.ReadInt32();
      break;
    case 0x8cd05765:
      to.mWallCheckDistance = in.ReadReal32();
      break;
    case 0x380589ab:
      to.x24_ = in.ReadReal32();
      break;
    case 0x566cdd9c:
      to.x28_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureHitReactionBehavior::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7132af5a:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureHitReactionBehavior::DeepCopyTo(const SLdrCreatureHitReactionBehavior& from, SLdrCreatureHitReactionBehavior& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.mWallCheckDistance = from.mWallCheckDistance;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
}

SLdrCreatureHitReactionBehavior SLdrCreatureHitReactionBehavior::MakeCopy(const SLdrCreatureHitReactionBehavior& from) {
  SLdrCreatureHitReactionBehavior copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureHitReactionBehavior);
