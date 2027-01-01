// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlayerVisorMP1EventCriteria.hpp"

SLdrPlayerVisorMP1EventCriteria::SLdrPlayerVisorMP1EventCriteria()
: mPlayerVisorMP1(ELdrPlayerVisorMP1(0)) {}

SLdrPlayerVisorMP1EventCriteria::~SLdrPlayerVisorMP1EventCriteria() {}

ETypedefInterfaceType SLdrPlayerVisorMP1EventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x8de0e586); }

void SLdrPlayerVisorMP1EventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPlayerVisorMP1EventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrPlayerVisorMP1EventCriteria > copy = rstl::make_ncrc_ptr< SLdrPlayerVisorMP1EventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPlayerVisorMP1EventCriteria::Load(SLdrPlayerVisorMP1EventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x099ced37:
      to.mPlayerVisorMP1 = LdrToEnum_PlayerVisorMP1(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlayerVisorMP1EventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPlayerVisorMP1EventCriteria::DeepCopyTo(const SLdrPlayerVisorMP1EventCriteria& from, SLdrPlayerVisorMP1EventCriteria& to) {
  to.mPlayerVisorMP1 = from.mPlayerVisorMP1;
}

SLdrPlayerVisorMP1EventCriteria SLdrPlayerVisorMP1EventCriteria::MakeCopy(const SLdrPlayerVisorMP1EventCriteria& from) {
  SLdrPlayerVisorMP1EventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPlayerVisorMP1EventCriteria);
