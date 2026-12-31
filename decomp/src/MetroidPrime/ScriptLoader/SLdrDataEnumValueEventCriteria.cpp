// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"

SLdrDataEnumValueEventCriteria::SLdrDataEnumValueEventCriteria()
: x8_(CDataEnumValue::Invalid()) {}

SLdrDataEnumValueEventCriteria::~SLdrDataEnumValueEventCriteria() {}

ETypedefInterfaceType SLdrDataEnumValueEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xa62a133d); }

void SLdrDataEnumValueEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDataEnumValueEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrDataEnumValueEventCriteria > copy = rstl::make_ncrc_ptr< SLdrDataEnumValueEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDataEnumValueEventCriteria::Load(SLdrDataEnumValueEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa6a2321c:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDataEnumValueEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDataEnumValueEventCriteria::DeepCopyTo(const SLdrDataEnumValueEventCriteria& from, SLdrDataEnumValueEventCriteria& to) {
  to.x8_ = from.x8_;
}

SLdrDataEnumValueEventCriteria SLdrDataEnumValueEventCriteria::MakeCopy(const SLdrDataEnumValueEventCriteria& from) {
  SLdrDataEnumValueEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDataEnumValueEventCriteria);
