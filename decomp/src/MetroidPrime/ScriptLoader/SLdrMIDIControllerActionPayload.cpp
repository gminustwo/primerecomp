// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDIControllerActionPayload.hpp"

SLdrMIDIControllerActionPayload::SLdrMIDIControllerActionPayload()
: x8_(0)
, xc_(0)
, x10_(0)
, x14_(0) {}

SLdrMIDIControllerActionPayload::~SLdrMIDIControllerActionPayload() {}

ETypedefInterfaceType SLdrMIDIControllerActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb95b6c4c); }

void SLdrMIDIControllerActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMIDIControllerActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrMIDIControllerActionPayload > copy = rstl::make_ncrc_ptr< SLdrMIDIControllerActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMIDIControllerActionPayload::Load(SLdrMIDIControllerActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x231a6bf9:
      to.x8_ = in.ReadUint32();
      break;
    case 0x3fb86f94:
      to.xc_ = in.ReadUint32();
      break;
    case 0xd8bc06ee:
      to.x10_ = in.ReadUint32();
      break;
    case 0x221983c1:
      to.x14_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDIControllerActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDIControllerActionPayload::DeepCopyTo(const SLdrMIDIControllerActionPayload& from, SLdrMIDIControllerActionPayload& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
}

SLdrMIDIControllerActionPayload SLdrMIDIControllerActionPayload::MakeCopy(const SLdrMIDIControllerActionPayload& from) {
  SLdrMIDIControllerActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMIDIControllerActionPayload);
