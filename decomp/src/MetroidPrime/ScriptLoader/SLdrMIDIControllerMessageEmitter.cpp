// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDIControllerMessageEmitter.hpp"

SLdrMIDIControllerMessageEmitter::SLdrMIDIControllerMessageEmitter()
: x8_(1)
, mMIDIControllerMessage(ELdrMIDIControllerMessage(64))
, x10_(0) {}

SLdrMIDIControllerMessageEmitter::~SLdrMIDIControllerMessageEmitter() {}

void SLdrMIDIControllerMessageEmitter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMIDIControllerMessageEmitter::Load(SLdrMIDIControllerMessageEmitter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe234e333:
      to.x8_ = in.ReadInt32();
      break;
    case 0xaf7b5282:
      to.mMIDIControllerMessage = LdrToEnum_MIDIControllerMessage(in);
      break;
    case 0xe0f7a3f4:
      to.x10_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDIControllerMessageEmitter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDIControllerMessageEmitter::DeepCopyTo(const SLdrMIDIControllerMessageEmitter& from, SLdrMIDIControllerMessageEmitter& to) {
  to.x8_ = from.x8_;
  to.mMIDIControllerMessage = from.mMIDIControllerMessage;
  to.x10_ = from.x10_;
}

SLdrMIDIControllerMessageEmitter SLdrMIDIControllerMessageEmitter::MakeCopy(const SLdrMIDIControllerMessageEmitter& from) {
  SLdrMIDIControllerMessageEmitter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMIDIControllerMessageEmitter);
