// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrArpeggiatorModeActionPayload.hpp"

SLdrArpeggiatorModeActionPayload::SLdrArpeggiatorModeActionPayload()
: mArpeggiatorMode(ELdrArpeggiatorMode(0)) {}

SLdrArpeggiatorModeActionPayload::~SLdrArpeggiatorModeActionPayload() {}

ETypedefInterfaceType SLdrArpeggiatorModeActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x58e36260); }

void SLdrArpeggiatorModeActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrArpeggiatorModeActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrArpeggiatorModeActionPayload > copy = rstl::make_ncrc_ptr< SLdrArpeggiatorModeActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrArpeggiatorModeActionPayload::Load(SLdrArpeggiatorModeActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0b955efd:
      to.mArpeggiatorMode = LdrToEnum_ArpeggiatorMode(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrArpeggiatorModeActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrArpeggiatorModeActionPayload::DeepCopyTo(const SLdrArpeggiatorModeActionPayload& from, SLdrArpeggiatorModeActionPayload& to) {
  to.mArpeggiatorMode = from.mArpeggiatorMode;
}

SLdrArpeggiatorModeActionPayload SLdrArpeggiatorModeActionPayload::MakeCopy(const SLdrArpeggiatorModeActionPayload& from) {
  SLdrArpeggiatorModeActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrArpeggiatorModeActionPayload);
