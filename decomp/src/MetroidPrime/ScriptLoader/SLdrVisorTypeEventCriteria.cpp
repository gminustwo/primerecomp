// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVisorTypeEventCriteria.hpp"

SLdrVisorTypeEventCriteria::SLdrVisorTypeEventCriteria()
: mVisorType(ELdrVisorType(0)) {}

SLdrVisorTypeEventCriteria::~SLdrVisorTypeEventCriteria() {}

ETypedefInterfaceType SLdrVisorTypeEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xefaf4378); }

void SLdrVisorTypeEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrVisorTypeEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrVisorTypeEventCriteria > copy = rstl::make_ncrc_ptr< SLdrVisorTypeEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrVisorTypeEventCriteria::Load(SLdrVisorTypeEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc2db7f6a:
      to.mVisorType = LdrToEnum_VisorType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVisorTypeEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrVisorTypeEventCriteria::DeepCopyTo(const SLdrVisorTypeEventCriteria& from, SLdrVisorTypeEventCriteria& to) {
  to.mVisorType = from.mVisorType;
}

SLdrVisorTypeEventCriteria SLdrVisorTypeEventCriteria::MakeCopy(const SLdrVisorTypeEventCriteria& from) {
  SLdrVisorTypeEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrVisorTypeEventCriteria);
