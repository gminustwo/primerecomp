// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIntEventCriteria.hpp"

SLdrIntEventCriteria::SLdrIntEventCriteria()
: x8_(0) {}

SLdrIntEventCriteria::~SLdrIntEventCriteria() {}

ETypedefInterfaceType SLdrIntEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x0ceae520); }

void SLdrIntEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrIntEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrIntEventCriteria > copy = rstl::make_ncrc_ptr< SLdrIntEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrIntEventCriteria::Load(SLdrIntEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa4ce0997:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIntEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrIntEventCriteria::DeepCopyTo(const SLdrIntEventCriteria& from, SLdrIntEventCriteria& to) {
  to.x8_ = from.x8_;
}

SLdrIntEventCriteria SLdrIntEventCriteria::MakeCopy(const SLdrIntEventCriteria& from) {
  SLdrIntEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrIntEventCriteria);
