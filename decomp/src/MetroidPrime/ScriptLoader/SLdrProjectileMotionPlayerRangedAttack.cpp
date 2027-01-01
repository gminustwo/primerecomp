// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionPlayerRangedAttack.hpp"

SLdrProjectileMotionPlayerRangedAttack::SLdrProjectileMotionPlayerRangedAttack()
: mMinImpulse(1e+01f)
, mMaxImpulse(1e+03f) {}

SLdrProjectileMotionPlayerRangedAttack::~SLdrProjectileMotionPlayerRangedAttack() {}

ETypedefInterfaceType SLdrProjectileMotionPlayerRangedAttack::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5587fd5c); }

void SLdrProjectileMotionPlayerRangedAttack::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProjectileMotionPlayerRangedAttack::Clone() const {
  rstl::ncrc_ptr< SLdrProjectileMotionPlayerRangedAttack > copy = rstl::make_ncrc_ptr< SLdrProjectileMotionPlayerRangedAttack >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProjectileMotionPlayerRangedAttack::Load(SLdrProjectileMotionPlayerRangedAttack& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x28c67520:
      SLdrProjectileMotionCommonData::Load(to.mProjectileMotionCommonData, in, context);
      break;
    case 0x84b97e0e:
      to.mMinImpulse = in.ReadReal32();
      break;
    case 0x57385910:
      to.mMaxImpulse = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileMotionPlayerRangedAttack::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x28c67520:
      size += SLdrProjectileMotionCommonData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileMotionPlayerRangedAttack::DeepCopyTo(const SLdrProjectileMotionPlayerRangedAttack& from, SLdrProjectileMotionPlayerRangedAttack& to) {
  SLdrProjectileMotionCommonData::DeepCopyTo(from.mProjectileMotionCommonData, to.mProjectileMotionCommonData);
  to.mMinImpulse = from.mMinImpulse;
  to.mMaxImpulse = from.mMaxImpulse;
}

SLdrProjectileMotionPlayerRangedAttack SLdrProjectileMotionPlayerRangedAttack::MakeCopy(const SLdrProjectileMotionPlayerRangedAttack& from) {
  SLdrProjectileMotionPlayerRangedAttack copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProjectileMotionPlayerRangedAttack);
