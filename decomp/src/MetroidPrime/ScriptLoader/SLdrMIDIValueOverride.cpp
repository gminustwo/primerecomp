// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDIValueOverride.hpp"

SLdrMIDIValueOverride::SLdrMIDIValueOverride()
: x8_(0) {}

SLdrMIDIValueOverride::~SLdrMIDIValueOverride() {}

ETypedefInterfaceType SLdrMIDIValueOverride::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x83a02668); }

void SLdrMIDIValueOverride::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMIDIValueOverride::Clone() const {
  rstl::ncrc_ptr< SLdrMIDIValueOverride > copy = rstl::make_ncrc_ptr< SLdrMIDIValueOverride >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMIDIValueOverride::Load(SLdrMIDIValueOverride& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x909537e8:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDIValueOverride::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDIValueOverride::DeepCopyTo(const SLdrMIDIValueOverride& from, SLdrMIDIValueOverride& to) {
  to.x8_ = from.x8_;
}

SLdrMIDIValueOverride SLdrMIDIValueOverride::MakeCopy(const SLdrMIDIValueOverride& from) {
  SLdrMIDIValueOverride copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMIDIValueOverride);
