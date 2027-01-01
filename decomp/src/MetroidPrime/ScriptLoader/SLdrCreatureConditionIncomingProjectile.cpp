// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureConditionIncomingProjectile.hpp"

SLdrCreatureConditionIncomingProjectile::SLdrCreatureConditionIncomingProjectile()
: mOnlyWeaponTypeSet()
, mIgnoredWeaponTypeSet()
, mMaxTime(1.0f)
, mExtraRadius(1.0f)
, mMaxDistanceAtRest(3.0f)
, mUseOnlyWeaponTypes(true) {}

SLdrCreatureConditionIncomingProjectile::~SLdrCreatureConditionIncomingProjectile() {}

ETypedefInterfaceType SLdrCreatureConditionIncomingProjectile::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xbda26328); }

void SLdrCreatureConditionIncomingProjectile::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreatureConditionIncomingProjectile::Clone() const {
  rstl::ncrc_ptr< SLdrCreatureConditionIncomingProjectile > copy = rstl::make_ncrc_ptr< SLdrCreatureConditionIncomingProjectile >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreatureConditionIncomingProjectile::Load(SLdrCreatureConditionIncomingProjectile& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x60bb844a:
      NScriptLoader::LoadValues(to.mOnlyWeaponTypes, in, context);
      break;
    case 0xc9e068b5:
      to.mOnlyWeaponTypeSet.AssignFromStream(in, context.GetArena());
      break;
    case 0xf633ec06:
      NScriptLoader::LoadValues(to.mIgnoredWeaponTypes, in, context);
      break;
    case 0x47309b62:
      to.mIgnoredWeaponTypeSet.AssignFromStream(in, context.GetArena());
      break;
    case 0x3e853fd9:
      to.mMaxTime = in.ReadReal32();
      break;
    case 0x8eed5132:
      to.mExtraRadius = in.ReadReal32();
      break;
    case 0x53cc437c:
      to.mMaxDistanceAtRest = in.ReadReal32();
      break;
    case 0xd71a260c:
      to.mUseOnlyWeaponTypes = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureConditionIncomingProjectile::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x60bb844a:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0xc9e068b5:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    case 0xf633ec06:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    case 0x47309b62:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureConditionIncomingProjectile::DeepCopyTo(const SLdrCreatureConditionIncomingProjectile& from, SLdrCreatureConditionIncomingProjectile& to) {
  to.mOnlyWeaponTypes = from.mOnlyWeaponTypes;
  to.mOnlyWeaponTypeSet = from.mOnlyWeaponTypeSet;
  to.mIgnoredWeaponTypes = from.mIgnoredWeaponTypes;
  to.mIgnoredWeaponTypeSet = from.mIgnoredWeaponTypeSet;
  to.mMaxTime = from.mMaxTime;
  to.mExtraRadius = from.mExtraRadius;
  to.mMaxDistanceAtRest = from.mMaxDistanceAtRest;
  to.mUseOnlyWeaponTypes = from.mUseOnlyWeaponTypes;
}

SLdrCreatureConditionIncomingProjectile SLdrCreatureConditionIncomingProjectile::MakeCopy(const SLdrCreatureConditionIncomingProjectile& from) {
  SLdrCreatureConditionIncomingProjectile copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreatureConditionIncomingProjectile);
