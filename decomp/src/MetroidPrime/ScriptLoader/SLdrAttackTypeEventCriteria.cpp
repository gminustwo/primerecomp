// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAttackTypeEventCriteria.hpp"

SLdrAttackTypeEventCriteria::SLdrAttackTypeEventCriteria()
: x8_(CDataEnumValue::Invalid()) {}

SLdrAttackTypeEventCriteria::~SLdrAttackTypeEventCriteria() {}

ETypedefInterfaceType SLdrAttackTypeEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xea065305); }

void SLdrAttackTypeEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAttackTypeEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrAttackTypeEventCriteria > copy = rstl::make_ncrc_ptr< SLdrAttackTypeEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAttackTypeEventCriteria::Load(SLdrAttackTypeEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1e5b36e7:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAttackTypeEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAttackTypeEventCriteria::DeepCopyTo(const SLdrAttackTypeEventCriteria& from, SLdrAttackTypeEventCriteria& to) {
  to.x8_ = from.x8_;
}

SLdrAttackTypeEventCriteria SLdrAttackTypeEventCriteria::MakeCopy(const SLdrAttackTypeEventCriteria& from) {
  SLdrAttackTypeEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAttackTypeEventCriteria);
