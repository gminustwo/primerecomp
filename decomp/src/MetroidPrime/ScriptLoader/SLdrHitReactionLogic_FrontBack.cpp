// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHitReactionLogic_FrontBack.hpp"

SLdrHitReactionLogic_FrontBack::SLdrHitReactionLogic_FrontBack()
: mSnap(false) {}

SLdrHitReactionLogic_FrontBack::~SLdrHitReactionLogic_FrontBack() {}

ETypedefInterfaceType SLdrHitReactionLogic_FrontBack::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe1f817e6); }

void SLdrHitReactionLogic_FrontBack::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrHitReactionLogic_FrontBack::Clone() const {
  rstl::ncrc_ptr< SLdrHitReactionLogic_FrontBack > copy = rstl::make_ncrc_ptr< SLdrHitReactionLogic_FrontBack >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrHitReactionLogic_FrontBack::Load(SLdrHitReactionLogic_FrontBack& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xec4eb4b0:
      to.mSnap = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHitReactionLogic_FrontBack::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHitReactionLogic_FrontBack::DeepCopyTo(const SLdrHitReactionLogic_FrontBack& from, SLdrHitReactionLogic_FrontBack& to) {
  to.mSnap = from.mSnap;
}

SLdrHitReactionLogic_FrontBack SLdrHitReactionLogic_FrontBack::MakeCopy(const SLdrHitReactionLogic_FrontBack& from) {
  SLdrHitReactionLogic_FrontBack copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrHitReactionLogic_FrontBack);
