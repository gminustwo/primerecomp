// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMovementContextActionPayload.hpp"

SLdrMovementContextActionPayload::SLdrMovementContextActionPayload()
: mMovementContext(ELdrMovementContext(0)) {}

SLdrMovementContextActionPayload::~SLdrMovementContextActionPayload() {}

ETypedefInterfaceType SLdrMovementContextActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf14344fa); }

void SLdrMovementContextActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMovementContextActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrMovementContextActionPayload > copy = rstl::make_ncrc_ptr< SLdrMovementContextActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMovementContextActionPayload::Load(SLdrMovementContextActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x21537b20:
      to.mMovementContext = LdrToEnum_MovementContext(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMovementContextActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMovementContextActionPayload::DeepCopyTo(const SLdrMovementContextActionPayload& from, SLdrMovementContextActionPayload& to) {
  to.mMovementContext = from.mMovementContext;
}

SLdrMovementContextActionPayload SLdrMovementContextActionPayload::MakeCopy(const SLdrMovementContextActionPayload& from) {
  SLdrMovementContextActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMovementContextActionPayload);
