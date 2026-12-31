// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHitReactionLogic_Creature.hpp"

SLdrHitReactionLogic_Creature::SLdrHitReactionLogic_Creature()
: mProceduralKnockbackDuration(0.25f)
, mSnap(true)
, mUseProceduralKnockback(false) {}

SLdrHitReactionLogic_Creature::~SLdrHitReactionLogic_Creature() {}

ETypedefInterfaceType SLdrHitReactionLogic_Creature::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x4390e231); }

void SLdrHitReactionLogic_Creature::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrHitReactionLogic_Creature::Clone() const {
  rstl::ncrc_ptr< SLdrHitReactionLogic_Creature > copy = rstl::make_ncrc_ptr< SLdrHitReactionLogic_Creature >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrHitReactionLogic_Creature::Load(SLdrHitReactionLogic_Creature& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8889828d:
      to.mProceduralKnockbackDuration = in.ReadReal32();
      break;
    case 0x4930087d:
      to.mSnap = in.ReadBool();
      break;
    case 0x2a4e0e37:
      to.mUseProceduralKnockback = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHitReactionLogic_Creature::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHitReactionLogic_Creature::DeepCopyTo(const SLdrHitReactionLogic_Creature& from, SLdrHitReactionLogic_Creature& to) {
  to.mProceduralKnockbackDuration = from.mProceduralKnockbackDuration;
  to.mSnap = from.mSnap;
  to.mUseProceduralKnockback = from.mUseProceduralKnockback;
}

SLdrHitReactionLogic_Creature SLdrHitReactionLogic_Creature::MakeCopy(const SLdrHitReactionLogic_Creature& from) {
  SLdrHitReactionLogic_Creature copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrHitReactionLogic_Creature);
