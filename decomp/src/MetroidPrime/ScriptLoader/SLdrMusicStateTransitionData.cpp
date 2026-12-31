// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMusicStateTransitionData.hpp"

SLdrMusicStateTransitionData::SLdrMusicStateTransitionData() {}

SLdrMusicStateTransitionData::~SLdrMusicStateTransitionData() {}

void SLdrMusicStateTransitionData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrMusicStateTransitionData::Load(SLdrMusicStateTransitionData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcc9f33f9:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMusicStateTransitionData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcc9f33f9:
      NScriptLoader::AddListSize< SLdrMixStateTransitionData >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMusicStateTransitionData::DeepCopyTo(const SLdrMusicStateTransitionData& from, SLdrMusicStateTransitionData& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrMusicStateTransitionData SLdrMusicStateTransitionData::MakeCopy(const SLdrMusicStateTransitionData& from) {
  SLdrMusicStateTransitionData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrMusicStateTransitionData);
