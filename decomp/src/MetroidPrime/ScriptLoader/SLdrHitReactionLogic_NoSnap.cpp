// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHitReactionLogic_NoSnap.hpp"

SLdrHitReactionLogic_NoSnap::SLdrHitReactionLogic_NoSnap() {}

SLdrHitReactionLogic_NoSnap::~SLdrHitReactionLogic_NoSnap() {}

ETypedefInterfaceType SLdrHitReactionLogic_NoSnap::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x1e36cc71); }

void SLdrHitReactionLogic_NoSnap::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrHitReactionLogic_NoSnap::Clone() const {
  rstl::ncrc_ptr< SLdrHitReactionLogic_NoSnap > copy = rstl::make_ncrc_ptr< SLdrHitReactionLogic_NoSnap >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrHitReactionLogic_NoSnap::Load(SLdrHitReactionLogic_NoSnap& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrHitReactionLogic_NoSnap::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHitReactionLogic_NoSnap::DeepCopyTo(const SLdrHitReactionLogic_NoSnap& from, SLdrHitReactionLogic_NoSnap& to) {
}

SLdrHitReactionLogic_NoSnap SLdrHitReactionLogic_NoSnap::MakeCopy(const SLdrHitReactionLogic_NoSnap& from) {
  SLdrHitReactionLogic_NoSnap copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrHitReactionLogic_NoSnap);
