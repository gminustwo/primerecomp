// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDIControllerEventCriteria.hpp"

SLdrMIDIControllerEventCriteria::SLdrMIDIControllerEventCriteria()
: mMIDIControllerMessage(ELdrMIDIControllerMessage(84)) {}

SLdrMIDIControllerEventCriteria::~SLdrMIDIControllerEventCriteria() {}

ETypedefInterfaceType SLdrMIDIControllerEventCriteria::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x63ab26c4); }

void SLdrMIDIControllerEventCriteria::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMIDIControllerEventCriteria::Clone() const {
  rstl::ncrc_ptr< SLdrMIDIControllerEventCriteria > copy = rstl::make_ncrc_ptr< SLdrMIDIControllerEventCriteria >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMIDIControllerEventCriteria::Load(SLdrMIDIControllerEventCriteria& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x65ddbf45:
      to.mMIDIControllerMessage = LdrToEnum_MIDIControllerMessage(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDIControllerEventCriteria::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDIControllerEventCriteria::DeepCopyTo(const SLdrMIDIControllerEventCriteria& from, SLdrMIDIControllerEventCriteria& to) {
  to.mMIDIControllerMessage = from.mMIDIControllerMessage;
}

SLdrMIDIControllerEventCriteria SLdrMIDIControllerEventCriteria::MakeCopy(const SLdrMIDIControllerEventCriteria& from) {
  SLdrMIDIControllerEventCriteria copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMIDIControllerEventCriteria);
