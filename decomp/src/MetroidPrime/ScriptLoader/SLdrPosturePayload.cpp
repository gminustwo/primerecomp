// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPosturePayload.hpp"

SLdrPosturePayload::SLdrPosturePayload()
: mPosture(ELdrPosture(1)) {}

SLdrPosturePayload::~SLdrPosturePayload() {}

ETypedefInterfaceType SLdrPosturePayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xac5f17a5); }

void SLdrPosturePayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPosturePayload::Clone() const {
  rstl::ncrc_ptr< SLdrPosturePayload > copy = rstl::make_ncrc_ptr< SLdrPosturePayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPosturePayload::Load(SLdrPosturePayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xee1bf512:
      to.mPosture = LdrToEnum_Posture(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPosturePayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPosturePayload::DeepCopyTo(const SLdrPosturePayload& from, SLdrPosturePayload& to) {
  to.mPosture = from.mPosture;
}

SLdrPosturePayload SLdrPosturePayload::MakeCopy(const SLdrPosturePayload& from) {
  SLdrPosturePayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPosturePayload);
