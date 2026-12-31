// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrToneSelectorSequence.hpp"

SLdrToneSelectorSequence::SLdrToneSelectorSequence() {}

SLdrToneSelectorSequence::~SLdrToneSelectorSequence() {}

void SLdrToneSelectorSequence::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrToneSelectorSequence::Load(SLdrToneSelectorSequence& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x56089c91:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrToneSelectorSequence::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x56089c91:
      NScriptLoader::AddValuesSize< int >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrToneSelectorSequence::DeepCopyTo(const SLdrToneSelectorSequence& from, SLdrToneSelectorSequence& to) {
  to.x8_ = from.x8_;
}

SLdrToneSelectorSequence SLdrToneSelectorSequence::MakeCopy(const SLdrToneSelectorSequence& from) {
  SLdrToneSelectorSequence copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrToneSelectorSequence);
