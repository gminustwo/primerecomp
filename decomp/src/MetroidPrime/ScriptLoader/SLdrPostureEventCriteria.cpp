// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPostureEventCriteria.hpp"

SLdrPostureEventCriteria::SLdrPostureEventCriteria()
: mPosture(ELdrPosture(0)) {}

SLdrPostureEventCriteria::~SLdrPostureEventCriteria() {}

ETypedefInterfaceType SLdrPostureEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5f8f982f); }

void SLdrPostureEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPostureEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrPostureEventCriteria > copy = rstl::make_ncrc_ptr< SLdrPostureEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPostureEventCriteria::Load(SLdrPostureEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x42dad37d:
      to.mPosture = LdrToEnum_Posture(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPostureEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPostureEventCriteria::DeepCopyTo(const SLdrPostureEventCriteria& from, SLdrPostureEventCriteria& to) {
  to.mPosture = from.mPosture;
}

SLdrPostureEventCriteria SLdrPostureEventCriteria::MakeCopy(const SLdrPostureEventCriteria& from) {
  SLdrPostureEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPostureEventCriteria);
