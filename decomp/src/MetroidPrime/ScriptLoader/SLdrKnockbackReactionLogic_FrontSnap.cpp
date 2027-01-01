// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrKnockbackReactionLogic_FrontSnap.hpp"

SLdrKnockbackReactionLogic_FrontSnap::SLdrKnockbackReactionLogic_FrontSnap() {}

SLdrKnockbackReactionLogic_FrontSnap::~SLdrKnockbackReactionLogic_FrontSnap() {}

ETypedefInterfaceType SLdrKnockbackReactionLogic_FrontSnap::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xd24f5784); }

void SLdrKnockbackReactionLogic_FrontSnap::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrKnockbackReactionLogic_FrontSnap::Clone() const {
  rstl::ncrc_ptr< SLdrKnockbackReactionLogic_FrontSnap > copy = rstl::make_ncrc_ptr< SLdrKnockbackReactionLogic_FrontSnap >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrKnockbackReactionLogic_FrontSnap::Load(SLdrKnockbackReactionLogic_FrontSnap& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
}

rstl::memory_description SLdrKnockbackReactionLogic_FrontSnap::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrKnockbackReactionLogic_FrontSnap::DeepCopyTo(const SLdrKnockbackReactionLogic_FrontSnap& from, SLdrKnockbackReactionLogic_FrontSnap& to) {
}

SLdrKnockbackReactionLogic_FrontSnap SLdrKnockbackReactionLogic_FrontSnap::MakeCopy(const SLdrKnockbackReactionLogic_FrontSnap& from) {
  SLdrKnockbackReactionLogic_FrontSnap copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrKnockbackReactionLogic_FrontSnap);
