// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEmitter.hpp"

SLdrMIDINoteEmitter::SLdrMIDINoteEmitter()
: x8_(1)
, xc_(64)
, x10_(64) {}

SLdrMIDINoteEmitter::~SLdrMIDINoteEmitter() {}

void SLdrMIDINoteEmitter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMIDINoteEmitter::Load(SLdrMIDINoteEmitter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbb9141e6:
      to.x8_ = in.ReadInt32();
      break;
    case 0x07e0a713:
      to.xc_ = in.ReadInt32();
      break;
    case 0xdc28ee9c:
      to.x10_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMIDINoteEmitter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMIDINoteEmitter::DeepCopyTo(const SLdrMIDINoteEmitter& from, SLdrMIDINoteEmitter& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrMIDINoteEmitter SLdrMIDINoteEmitter::MakeCopy(const SLdrMIDINoteEmitter& from) {
  SLdrMIDINoteEmitter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMIDINoteEmitter);
