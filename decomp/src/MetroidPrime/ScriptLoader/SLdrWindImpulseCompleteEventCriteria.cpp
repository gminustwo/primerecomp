// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWindImpulseCompleteEventCriteria.hpp"

SLdrWindImpulseCompleteEventCriteria::SLdrWindImpulseCompleteEventCriteria()
: mWindImpulseChannel(ELdrWindImpulseChannel(0)) {}

SLdrWindImpulseCompleteEventCriteria::~SLdrWindImpulseCompleteEventCriteria() {}

ETypedefInterfaceType SLdrWindImpulseCompleteEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xa1e65289); }

void SLdrWindImpulseCompleteEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrWindImpulseCompleteEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrWindImpulseCompleteEventCriteria > copy = rstl::make_ncrc_ptr< SLdrWindImpulseCompleteEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrWindImpulseCompleteEventCriteria::Load(SLdrWindImpulseCompleteEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x77cfd9a1:
      to.mWindImpulseChannel = LdrToEnum_WindImpulseChannel(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWindImpulseCompleteEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWindImpulseCompleteEventCriteria::DeepCopyTo(const SLdrWindImpulseCompleteEventCriteria& from, SLdrWindImpulseCompleteEventCriteria& to) {
  to.mWindImpulseChannel = from.mWindImpulseChannel;
}

SLdrWindImpulseCompleteEventCriteria SLdrWindImpulseCompleteEventCriteria::MakeCopy(const SLdrWindImpulseCompleteEventCriteria& from) {
  SLdrWindImpulseCompleteEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrWindImpulseCompleteEventCriteria);
