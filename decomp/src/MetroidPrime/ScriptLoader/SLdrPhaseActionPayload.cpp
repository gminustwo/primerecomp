// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhaseActionPayload.hpp"

SLdrPhaseActionPayload::SLdrPhaseActionPayload()
: x8_(0) {}

SLdrPhaseActionPayload::~SLdrPhaseActionPayload() {}

ETypedefInterfaceType SLdrPhaseActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x22647f6f); }

void SLdrPhaseActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPhaseActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrPhaseActionPayload > copy = rstl::make_ncrc_ptr< SLdrPhaseActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPhaseActionPayload::Load(SLdrPhaseActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd8c69f24:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhaseActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPhaseActionPayload::DeepCopyTo(const SLdrPhaseActionPayload& from, SLdrPhaseActionPayload& to) {
  to.x8_ = from.x8_;
}

SLdrPhaseActionPayload SLdrPhaseActionPayload::MakeCopy(const SLdrPhaseActionPayload& from) {
  SLdrPhaseActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPhaseActionPayload);
