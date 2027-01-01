// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrContextInteractionStateEventCriteria.hpp"

SLdrContextInteractionStateEventCriteria::SLdrContextInteractionStateEventCriteria()
: mContextInteractionState(ELdrContextInteractionState(0)) {}

SLdrContextInteractionStateEventCriteria::~SLdrContextInteractionStateEventCriteria() {}

ETypedefInterfaceType SLdrContextInteractionStateEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x322bfeb1); }

void SLdrContextInteractionStateEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrContextInteractionStateEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrContextInteractionStateEventCriteria > copy = rstl::make_ncrc_ptr< SLdrContextInteractionStateEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrContextInteractionStateEventCriteria::Load(SLdrContextInteractionStateEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd67ba408:
      to.mContextInteractionState = LdrToEnum_ContextInteractionState(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrContextInteractionStateEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrContextInteractionStateEventCriteria::DeepCopyTo(const SLdrContextInteractionStateEventCriteria& from, SLdrContextInteractionStateEventCriteria& to) {
  to.mContextInteractionState = from.mContextInteractionState;
}

SLdrContextInteractionStateEventCriteria SLdrContextInteractionStateEventCriteria::MakeCopy(const SLdrContextInteractionStateEventCriteria& from) {
  SLdrContextInteractionStateEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrContextInteractionStateEventCriteria);
