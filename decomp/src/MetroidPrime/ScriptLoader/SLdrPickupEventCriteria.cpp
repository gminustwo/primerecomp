// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickupEventCriteria.hpp"

SLdrPickupEventCriteria::SLdrPickupEventCriteria()
: x8_(CDataEnumValue::Invalid())
, xc_(CDataEnumValue::Invalid()) {}

SLdrPickupEventCriteria::~SLdrPickupEventCriteria() {}

ETypedefInterfaceType SLdrPickupEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x05b00054); }

void SLdrPickupEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPickupEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrPickupEventCriteria > copy = rstl::make_ncrc_ptr< SLdrPickupEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPickupEventCriteria::Load(SLdrPickupEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfb678240:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0xf6b883e5:
      to.xc_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickupEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPickupEventCriteria::DeepCopyTo(const SLdrPickupEventCriteria& from, SLdrPickupEventCriteria& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrPickupEventCriteria SLdrPickupEventCriteria::MakeCopy(const SLdrPickupEventCriteria& from) {
  SLdrPickupEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPickupEventCriteria);
