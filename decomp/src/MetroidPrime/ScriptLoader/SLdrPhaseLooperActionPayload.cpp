// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhaseLooperActionPayload.hpp"

SLdrPhaseLooperActionPayload::SLdrPhaseLooperActionPayload()
: x8_(0)
, xc_(1.0f)
, x10_(1.0f)
, x14_(0)
, x18_(false) {}

SLdrPhaseLooperActionPayload::~SLdrPhaseLooperActionPayload() {}

ETypedefInterfaceType SLdrPhaseLooperActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x90f5e5e5); }

void SLdrPhaseLooperActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPhaseLooperActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrPhaseLooperActionPayload > copy = rstl::make_ncrc_ptr< SLdrPhaseLooperActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPhaseLooperActionPayload::Load(SLdrPhaseLooperActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8bc1f252:
      to.x8_ = in.ReadUint32();
      break;
    case 0x105c9bdc:
      to.xc_ = in.ReadReal32();
      break;
    case 0x0424daca:
      to.x10_ = in.ReadReal32();
      break;
    case 0x48d068e0:
      to.x14_ = in.ReadUint32();
      break;
    case 0xff7b553a:
      to.x18_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhaseLooperActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPhaseLooperActionPayload::DeepCopyTo(const SLdrPhaseLooperActionPayload& from, SLdrPhaseLooperActionPayload& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
}

SLdrPhaseLooperActionPayload SLdrPhaseLooperActionPayload::MakeCopy(const SLdrPhaseLooperActionPayload& from) {
  SLdrPhaseLooperActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPhaseLooperActionPayload);
