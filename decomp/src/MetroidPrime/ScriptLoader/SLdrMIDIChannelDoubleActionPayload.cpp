// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDIChannelDoubleActionPayload.hpp"

SLdrMIDIChannelDoubleActionPayload::SLdrMIDIChannelDoubleActionPayload()
: x8_(1)
, xc_(0)
, x10_(false) {}

SLdrMIDIChannelDoubleActionPayload::~SLdrMIDIChannelDoubleActionPayload() {}

ETypedefInterfaceType SLdrMIDIChannelDoubleActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xa90d69d5); }

void SLdrMIDIChannelDoubleActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMIDIChannelDoubleActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrMIDIChannelDoubleActionPayload > copy = rstl::make_ncrc_ptr< SLdrMIDIChannelDoubleActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMIDIChannelDoubleActionPayload::Load(SLdrMIDIChannelDoubleActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7894c038:
      to.x8_ = in.ReadInt32();
      break;
    case 0x7d475703:
      to.xc_ = in.ReadUint32();
      break;
    case 0xd6109acf:
      to.x10_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDIChannelDoubleActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDIChannelDoubleActionPayload::DeepCopyTo(const SLdrMIDIChannelDoubleActionPayload& from, SLdrMIDIChannelDoubleActionPayload& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrMIDIChannelDoubleActionPayload SLdrMIDIChannelDoubleActionPayload::MakeCopy(const SLdrMIDIChannelDoubleActionPayload& from) {
  SLdrMIDIChannelDoubleActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMIDIChannelDoubleActionPayload);
