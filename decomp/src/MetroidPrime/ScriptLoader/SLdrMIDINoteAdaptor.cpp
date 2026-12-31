// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDINoteAdaptor.hpp"

SLdrMIDINoteAdaptor::SLdrMIDINoteAdaptor()
: x8_(36) {}

SLdrMIDINoteAdaptor::~SLdrMIDINoteAdaptor() {}

void SLdrMIDINoteAdaptor::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMIDINoteAdaptor::Load(SLdrMIDINoteAdaptor& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x928667b4:
      to.x8_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDINoteAdaptor::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDINoteAdaptor::DeepCopyTo(const SLdrMIDINoteAdaptor& from, SLdrMIDINoteAdaptor& to) {
  to.x8_ = from.x8_;
}

SLdrMIDINoteAdaptor SLdrMIDINoteAdaptor::MakeCopy(const SLdrMIDINoteAdaptor& from) {
  SLdrMIDINoteAdaptor copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMIDINoteAdaptor);
