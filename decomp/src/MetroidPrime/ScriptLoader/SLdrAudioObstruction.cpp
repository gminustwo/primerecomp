// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioObstruction.hpp"

SLdrAudioObstruction::SLdrAudioObstruction()
: mAudioObstructionType(ELdrAudioObstructionType(0)) {}

SLdrAudioObstruction::~SLdrAudioObstruction() {}

void SLdrAudioObstruction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioObstruction::Load(SLdrAudioObstruction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9e594d71:
      to.mAudioObstructionType = LdrToEnum_AudioObstructionType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioObstruction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAudioObstruction::DeepCopyTo(const SLdrAudioObstruction& from, SLdrAudioObstruction& to) {
  to.mAudioObstructionType = from.mAudioObstructionType;
}

SLdrAudioObstruction SLdrAudioObstruction::MakeCopy(const SLdrAudioObstruction& from) {
  SLdrAudioObstruction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioObstruction);
