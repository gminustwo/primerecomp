// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileTypeEventCriteria.hpp"

SLdrProjectileTypeEventCriteria::SLdrProjectileTypeEventCriteria()
: x8_(1) {}

SLdrProjectileTypeEventCriteria::~SLdrProjectileTypeEventCriteria() {}

ETypedefInterfaceType SLdrProjectileTypeEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x90c7584d); }

void SLdrProjectileTypeEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProjectileTypeEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrProjectileTypeEventCriteria > copy = rstl::make_ncrc_ptr< SLdrProjectileTypeEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProjectileTypeEventCriteria::Load(SLdrProjectileTypeEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x990400ef:
      to.x8_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileTypeEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrProjectileTypeEventCriteria::DeepCopyTo(const SLdrProjectileTypeEventCriteria& from, SLdrProjectileTypeEventCriteria& to) {
  to.x8_ = from.x8_;
}

SLdrProjectileTypeEventCriteria SLdrProjectileTypeEventCriteria::MakeCopy(const SLdrProjectileTypeEventCriteria& from) {
  SLdrProjectileTypeEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProjectileTypeEventCriteria);
