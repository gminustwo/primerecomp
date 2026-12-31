// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEqualsIntegerEventCriteria.hpp"

SLdrDataEnumValueEqualsIntegerEventCriteria::SLdrDataEnumValueEqualsIntegerEventCriteria()
: x8_(CDataEnumValue::Invalid())
, xc_(0) {}

SLdrDataEnumValueEqualsIntegerEventCriteria::~SLdrDataEnumValueEqualsIntegerEventCriteria() {}

ETypedefInterfaceType SLdrDataEnumValueEqualsIntegerEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xdc0cc904); }

void SLdrDataEnumValueEqualsIntegerEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDataEnumValueEqualsIntegerEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrDataEnumValueEqualsIntegerEventCriteria > copy = rstl::make_ncrc_ptr< SLdrDataEnumValueEqualsIntegerEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDataEnumValueEqualsIntegerEventCriteria::Load(SLdrDataEnumValueEqualsIntegerEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x75e6e10d:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x916925a1:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDataEnumValueEqualsIntegerEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDataEnumValueEqualsIntegerEventCriteria::DeepCopyTo(const SLdrDataEnumValueEqualsIntegerEventCriteria& from, SLdrDataEnumValueEqualsIntegerEventCriteria& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrDataEnumValueEqualsIntegerEventCriteria SLdrDataEnumValueEqualsIntegerEventCriteria::MakeCopy(const SLdrDataEnumValueEqualsIntegerEventCriteria& from) {
  SLdrDataEnumValueEqualsIntegerEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDataEnumValueEqualsIntegerEventCriteria);
