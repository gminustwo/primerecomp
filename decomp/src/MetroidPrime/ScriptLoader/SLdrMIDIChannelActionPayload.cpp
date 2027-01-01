// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDIChannelActionPayload.hpp"

SLdrMIDIChannelActionPayload::SLdrMIDIChannelActionPayload()
: x8_(0) {}

SLdrMIDIChannelActionPayload::~SLdrMIDIChannelActionPayload() {}

ETypedefInterfaceType SLdrMIDIChannelActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x6c015db9); }

void SLdrMIDIChannelActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMIDIChannelActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrMIDIChannelActionPayload > copy = rstl::make_ncrc_ptr< SLdrMIDIChannelActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMIDIChannelActionPayload::Load(SLdrMIDIChannelActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe4604f0d:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDIChannelActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDIChannelActionPayload::DeepCopyTo(const SLdrMIDIChannelActionPayload& from, SLdrMIDIChannelActionPayload& to) {
  to.x8_ = from.x8_;
}

SLdrMIDIChannelActionPayload SLdrMIDIChannelActionPayload::MakeCopy(const SLdrMIDIChannelActionPayload& from) {
  SLdrMIDIChannelActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMIDIChannelActionPayload);
