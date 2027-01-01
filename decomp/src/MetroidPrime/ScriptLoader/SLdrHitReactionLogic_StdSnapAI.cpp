// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHitReactionLogic_StdSnapAI.hpp"

SLdrHitReactionLogic_StdSnapAI::SLdrHitReactionLogic_StdSnapAI()
: mSnap(true) {}

SLdrHitReactionLogic_StdSnapAI::~SLdrHitReactionLogic_StdSnapAI() {}

ETypedefInterfaceType SLdrHitReactionLogic_StdSnapAI::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x8881b5ef); }

void SLdrHitReactionLogic_StdSnapAI::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrHitReactionLogic_StdSnapAI::Clone() const {
  rstl::ncrc_ptr< SLdrHitReactionLogic_StdSnapAI > copy = rstl::make_ncrc_ptr< SLdrHitReactionLogic_StdSnapAI >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrHitReactionLogic_StdSnapAI::Load(SLdrHitReactionLogic_StdSnapAI& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd2e07cda:
      to.mSnap = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHitReactionLogic_StdSnapAI::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHitReactionLogic_StdSnapAI::DeepCopyTo(const SLdrHitReactionLogic_StdSnapAI& from, SLdrHitReactionLogic_StdSnapAI& to) {
  to.mSnap = from.mSnap;
}

SLdrHitReactionLogic_StdSnapAI SLdrHitReactionLogic_StdSnapAI::MakeCopy(const SLdrHitReactionLogic_StdSnapAI& from) {
  SLdrHitReactionLogic_StdSnapAI copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrHitReactionLogic_StdSnapAI);
