// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDINamedControllerActionPayload.hpp"

SLdrMIDINamedControllerActionPayload::SLdrMIDINamedControllerActionPayload()
: mMIDIControllerMessage(ELdrMIDIControllerMessage(64))
, xc_(0) {}

SLdrMIDINamedControllerActionPayload::~SLdrMIDINamedControllerActionPayload() {}

ETypedefInterfaceType SLdrMIDINamedControllerActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x0bb1c284); }

void SLdrMIDINamedControllerActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMIDINamedControllerActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrMIDINamedControllerActionPayload > copy = rstl::make_ncrc_ptr< SLdrMIDINamedControllerActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMIDINamedControllerActionPayload::Load(SLdrMIDINamedControllerActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf4c5013e:
      to.mMIDIControllerMessage = LdrToEnum_MIDIControllerMessage(in);
      break;
    case 0x2ecc1a82:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDINamedControllerActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDINamedControllerActionPayload::DeepCopyTo(const SLdrMIDINamedControllerActionPayload& from, SLdrMIDINamedControllerActionPayload& to) {
  to.mMIDIControllerMessage = from.mMIDIControllerMessage;
  to.xc_ = from.xc_;
}

SLdrMIDINamedControllerActionPayload SLdrMIDINamedControllerActionPayload::MakeCopy(const SLdrMIDINamedControllerActionPayload& from) {
  SLdrMIDINamedControllerActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMIDINamedControllerActionPayload);
