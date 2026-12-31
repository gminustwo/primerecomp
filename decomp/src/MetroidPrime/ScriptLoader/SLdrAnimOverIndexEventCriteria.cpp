// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimOverIndexEventCriteria.hpp"

SLdrAnimOverIndexEventCriteria::SLdrAnimOverIndexEventCriteria()
: x8_(0) {}

SLdrAnimOverIndexEventCriteria::~SLdrAnimOverIndexEventCriteria() {}

ETypedefInterfaceType SLdrAnimOverIndexEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x7c1c5173); }

void SLdrAnimOverIndexEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAnimOverIndexEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrAnimOverIndexEventCriteria > copy = rstl::make_ncrc_ptr< SLdrAnimOverIndexEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAnimOverIndexEventCriteria::Load(SLdrAnimOverIndexEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xca9d6bdc:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimOverIndexEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAnimOverIndexEventCriteria::DeepCopyTo(const SLdrAnimOverIndexEventCriteria& from, SLdrAnimOverIndexEventCriteria& to) {
  to.x8_ = from.x8_;
}

SLdrAnimOverIndexEventCriteria SLdrAnimOverIndexEventCriteria::MakeCopy(const SLdrAnimOverIndexEventCriteria& from) {
  SLdrAnimOverIndexEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAnimOverIndexEventCriteria);
