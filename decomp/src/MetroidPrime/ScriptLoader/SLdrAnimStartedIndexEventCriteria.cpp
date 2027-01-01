// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnimStartedIndexEventCriteria.hpp"

SLdrAnimStartedIndexEventCriteria::SLdrAnimStartedIndexEventCriteria()
: x8_(0) {}

SLdrAnimStartedIndexEventCriteria::~SLdrAnimStartedIndexEventCriteria() {}

ETypedefInterfaceType SLdrAnimStartedIndexEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x0fc308e0); }

void SLdrAnimStartedIndexEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAnimStartedIndexEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrAnimStartedIndexEventCriteria > copy = rstl::make_ncrc_ptr< SLdrAnimStartedIndexEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAnimStartedIndexEventCriteria::Load(SLdrAnimStartedIndexEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe74372ce:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnimStartedIndexEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAnimStartedIndexEventCriteria::DeepCopyTo(const SLdrAnimStartedIndexEventCriteria& from, SLdrAnimStartedIndexEventCriteria& to) {
  to.x8_ = from.x8_;
}

SLdrAnimStartedIndexEventCriteria SLdrAnimStartedIndexEventCriteria::MakeCopy(const SLdrAnimStartedIndexEventCriteria& from) {
  SLdrAnimStartedIndexEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAnimStartedIndexEventCriteria);
