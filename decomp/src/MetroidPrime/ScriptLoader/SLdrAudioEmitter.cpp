// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioEmitter.hpp"

SLdrAudioEmitter::SLdrAudioEmitter()
: x8_(0)
, xc_(true) {}

SLdrAudioEmitter::~SLdrAudioEmitter() {}

void SLdrAudioEmitter::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioEmitter::Load(SLdrAudioEmitter& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x29af9ca1:
      to.x8_ = in.ReadUint32();
      break;
    case 0xcf131d96:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioEmitter::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAudioEmitter::DeepCopyTo(const SLdrAudioEmitter& from, SLdrAudioEmitter& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrAudioEmitter SLdrAudioEmitter::MakeCopy(const SLdrAudioEmitter& from) {
  SLdrAudioEmitter copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioEmitter);
