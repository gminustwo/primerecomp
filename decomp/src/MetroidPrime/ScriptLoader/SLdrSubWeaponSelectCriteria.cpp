// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSubWeaponSelectCriteria.hpp"

SLdrSubWeaponSelectCriteria::SLdrSubWeaponSelectCriteria()
: x8_(ELdrPlayerSubWeapon(1))
, xc_(ELdrPlayerSubWeapon(1)) {}

SLdrSubWeaponSelectCriteria::~SLdrSubWeaponSelectCriteria() {}

ETypedefInterfaceType SLdrSubWeaponSelectCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe65f6844); }

void SLdrSubWeaponSelectCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSubWeaponSelectCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrSubWeaponSelectCriteria > copy = rstl::make_ncrc_ptr< SLdrSubWeaponSelectCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSubWeaponSelectCriteria::Load(SLdrSubWeaponSelectCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf8715025:
      to.x8_ = LdrToEnum_PlayerSubWeapon(in);
      break;
    case 0xc901272c:
      to.xc_ = LdrToEnum_PlayerSubWeapon(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSubWeaponSelectCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSubWeaponSelectCriteria::DeepCopyTo(const SLdrSubWeaponSelectCriteria& from, SLdrSubWeaponSelectCriteria& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrSubWeaponSelectCriteria SLdrSubWeaponSelectCriteria::MakeCopy(const SLdrSubWeaponSelectCriteria& from) {
  SLdrSubWeaponSelectCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSubWeaponSelectCriteria);
