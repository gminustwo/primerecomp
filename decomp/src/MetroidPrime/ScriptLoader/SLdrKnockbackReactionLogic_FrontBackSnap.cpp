// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrKnockbackReactionLogic_FrontBackSnap.hpp"

SLdrKnockbackReactionLogic_FrontBackSnap::SLdrKnockbackReactionLogic_FrontBackSnap() {}

SLdrKnockbackReactionLogic_FrontBackSnap::~SLdrKnockbackReactionLogic_FrontBackSnap() {}

ETypedefInterfaceType SLdrKnockbackReactionLogic_FrontBackSnap::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xcbd5ee5f); }

void SLdrKnockbackReactionLogic_FrontBackSnap::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrKnockbackReactionLogic_FrontBackSnap::Clone() const {
  rstl::ncrc_ptr< SLdrKnockbackReactionLogic_FrontBackSnap > copy = rstl::make_ncrc_ptr< SLdrKnockbackReactionLogic_FrontBackSnap >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrKnockbackReactionLogic_FrontBackSnap::Load(SLdrKnockbackReactionLogic_FrontBackSnap& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrKnockbackReactionLogic_FrontBackSnap::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrKnockbackReactionLogic_FrontBackSnap::DeepCopyTo(const SLdrKnockbackReactionLogic_FrontBackSnap& from, SLdrKnockbackReactionLogic_FrontBackSnap& to) {
}

SLdrKnockbackReactionLogic_FrontBackSnap SLdrKnockbackReactionLogic_FrontBackSnap::MakeCopy(const SLdrKnockbackReactionLogic_FrontBackSnap& from) {
  SLdrKnockbackReactionLogic_FrontBackSnap copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrKnockbackReactionLogic_FrontBackSnap);
