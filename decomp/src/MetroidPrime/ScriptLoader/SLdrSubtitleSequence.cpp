// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSubtitleSequence.hpp"

SLdrSubtitleSequence::SLdrSubtitleSequence() {}

SLdrSubtitleSequence::~SLdrSubtitleSequence() {}

void SLdrSubtitleSequence::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSubtitleSequence::Load(SLdrSubtitleSequence& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9582ab4a:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSubtitleSequence::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9582ab4a:
      NScriptLoader::AddListSize< SLdrSubtitle >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSubtitleSequence::DeepCopyTo(const SLdrSubtitleSequence& from, SLdrSubtitleSequence& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrSubtitleSequence SLdrSubtitleSequence::MakeCopy(const SLdrSubtitleSequence& from) {
  SLdrSubtitleSequence copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSubtitleSequence);
