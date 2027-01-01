// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSimpleSound.hpp"

SLdrSimpleSound::SLdrSimpleSound() {}

SLdrSimpleSound::~SLdrSimpleSound() {}

void SLdrSimpleSound::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSimpleSound::Load(SLdrSimpleSound& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xaa1f804c:
      SLdrTunableSoundData::Load(to.mTunableSoundData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSimpleSound::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xaa1f804c:
      size += SLdrTunableSoundData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSimpleSound::DeepCopyTo(const SLdrSimpleSound& from, SLdrSimpleSound& to) {
  SLdrTunableSoundData::DeepCopyTo(from.mTunableSoundData, to.mTunableSoundData);
}

SLdrSimpleSound SLdrSimpleSound::MakeCopy(const SLdrSimpleSound& from) {
  SLdrSimpleSound copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSimpleSound);
