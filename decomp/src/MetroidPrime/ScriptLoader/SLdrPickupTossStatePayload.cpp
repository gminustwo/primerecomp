// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPickupTossStatePayload.hpp"

SLdrPickupTossStatePayload::SLdrPickupTossStatePayload()
: mPickupTossState(ELdrPickupTossState(0)) {}

SLdrPickupTossStatePayload::~SLdrPickupTossStatePayload() {}

ETypedefInterfaceType SLdrPickupTossStatePayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x4cead793); }

void SLdrPickupTossStatePayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPickupTossStatePayload::Clone() const {
  rstl::ncrc_ptr< SLdrPickupTossStatePayload > copy = rstl::make_ncrc_ptr< SLdrPickupTossStatePayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPickupTossStatePayload::Load(SLdrPickupTossStatePayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x92a29869:
      to.mPickupTossState = LdrToEnum_PickupTossState(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPickupTossStatePayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPickupTossStatePayload::DeepCopyTo(const SLdrPickupTossStatePayload& from, SLdrPickupTossStatePayload& to) {
  to.mPickupTossState = from.mPickupTossState;
}

SLdrPickupTossStatePayload SLdrPickupTossStatePayload::MakeCopy(const SLdrPickupTossStatePayload& from) {
  SLdrPickupTossStatePayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPickupTossStatePayload);
