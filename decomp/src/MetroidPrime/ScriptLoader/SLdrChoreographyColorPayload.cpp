// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrChoreographyColorPayload.hpp"

SLdrChoreographyColorPayload::SLdrChoreographyColorPayload()
: mChoreographyColor(ELdrChoreographyColor(0)) {}

SLdrChoreographyColorPayload::~SLdrChoreographyColorPayload() {}

ETypedefInterfaceType SLdrChoreographyColorPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb95151fc); }

void SLdrChoreographyColorPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrChoreographyColorPayload::Clone() const {
  rstl::ncrc_ptr< SLdrChoreographyColorPayload > copy = rstl::make_ncrc_ptr< SLdrChoreographyColorPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrChoreographyColorPayload::Load(SLdrChoreographyColorPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd38ed528:
      to.mChoreographyColor = LdrToEnum_ChoreographyColor(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrChoreographyColorPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrChoreographyColorPayload::DeepCopyTo(const SLdrChoreographyColorPayload& from, SLdrChoreographyColorPayload& to) {
  to.mChoreographyColor = from.mChoreographyColor;
}

SLdrChoreographyColorPayload SLdrChoreographyColorPayload::MakeCopy(const SLdrChoreographyColorPayload& from) {
  SLdrChoreographyColorPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrChoreographyColorPayload);
