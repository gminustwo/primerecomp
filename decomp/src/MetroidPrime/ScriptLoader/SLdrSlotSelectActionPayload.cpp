// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSlotSelectActionPayload.hpp"

SLdrSlotSelectActionPayload::SLdrSlotSelectActionPayload()
: mSlotSelectType(ELdrSlotSelectType(1)) {}

SLdrSlotSelectActionPayload::~SLdrSlotSelectActionPayload() {}

ETypedefInterfaceType SLdrSlotSelectActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x1dd71ca2); }

void SLdrSlotSelectActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSlotSelectActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrSlotSelectActionPayload > copy = rstl::make_ncrc_ptr< SLdrSlotSelectActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSlotSelectActionPayload::Load(SLdrSlotSelectActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x64ca74e4:
      to.mSlotSelectType = LdrToEnum_SlotSelectType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSlotSelectActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSlotSelectActionPayload::DeepCopyTo(const SLdrSlotSelectActionPayload& from, SLdrSlotSelectActionPayload& to) {
  to.mSlotSelectType = from.mSlotSelectType;
}

SLdrSlotSelectActionPayload SLdrSlotSelectActionPayload::MakeCopy(const SLdrSlotSelectActionPayload& from) {
  SLdrSlotSelectActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSlotSelectActionPayload);
