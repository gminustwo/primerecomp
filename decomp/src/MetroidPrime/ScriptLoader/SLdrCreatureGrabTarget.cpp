// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureGrabTarget.hpp"

SLdrCreatureGrabTarget::SLdrCreatureGrabTarget()
: x8_()
, x70_(rstl::string_l("")) {}

SLdrCreatureGrabTarget::~SLdrCreatureGrabTarget() {}

void SLdrCreatureGrabTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCreatureGrabTarget::Load(SLdrCreatureGrabTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x857b1acb:
      to.x8_.AssignFromStream(in, context.GetArena());
      break;
    case 0x16cd8976:
      to.x70_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureGrabTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x857b1acb:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureGrabTarget::DeepCopyTo(const SLdrCreatureGrabTarget& from, SLdrCreatureGrabTarget& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x70_, to.x70_);
}

SLdrCreatureGrabTarget SLdrCreatureGrabTarget::MakeCopy(const SLdrCreatureGrabTarget& from) {
  SLdrCreatureGrabTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCreatureGrabTarget);
