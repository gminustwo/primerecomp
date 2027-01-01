// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRumbleEmitter.hpp"

SLdrRumbleEmitter::SLdrRumbleEmitter()
: x8_(CDataEnumValue::Invalid()) {}

SLdrRumbleEmitter::~SLdrRumbleEmitter() {}

void SLdrRumbleEmitter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRumbleEmitter::Load(SLdrRumbleEmitter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8de8268c:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRumbleEmitter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRumbleEmitter::DeepCopyTo(const SLdrRumbleEmitter& from, SLdrRumbleEmitter& to) {
  to.x8_ = from.x8_;
}

SLdrRumbleEmitter SLdrRumbleEmitter::MakeCopy(const SLdrRumbleEmitter& from) {
  SLdrRumbleEmitter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRumbleEmitter);
