// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHitReactionLogic_FrontSnapTopAllowed.hpp"

SLdrHitReactionLogic_FrontSnapTopAllowed::SLdrHitReactionLogic_FrontSnapTopAllowed()
: mSnap(true)
, mSnapTop(false) {}

SLdrHitReactionLogic_FrontSnapTopAllowed::~SLdrHitReactionLogic_FrontSnapTopAllowed() {}

ETypedefInterfaceType SLdrHitReactionLogic_FrontSnapTopAllowed::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x1bedd375); }

void SLdrHitReactionLogic_FrontSnapTopAllowed::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrHitReactionLogic_FrontSnapTopAllowed::Clone() const {
  rstl::ncrc_ptr< SLdrHitReactionLogic_FrontSnapTopAllowed > copy = rstl::make_ncrc_ptr< SLdrHitReactionLogic_FrontSnapTopAllowed >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrHitReactionLogic_FrontSnapTopAllowed::Load(SLdrHitReactionLogic_FrontSnapTopAllowed& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x27544ac6:
      to.mSnap = in.ReadBool();
      break;
    case 0x6481dc77:
      to.mSnapTop = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHitReactionLogic_FrontSnapTopAllowed::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHitReactionLogic_FrontSnapTopAllowed::DeepCopyTo(const SLdrHitReactionLogic_FrontSnapTopAllowed& from, SLdrHitReactionLogic_FrontSnapTopAllowed& to) {
  to.mSnap = from.mSnap;
  to.mSnapTop = from.mSnapTop;
}

SLdrHitReactionLogic_FrontSnapTopAllowed SLdrHitReactionLogic_FrontSnapTopAllowed::MakeCopy(const SLdrHitReactionLogic_FrontSnapTopAllowed& from) {
  SLdrHitReactionLogic_FrontSnapTopAllowed copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrHitReactionLogic_FrontSnapTopAllowed);
