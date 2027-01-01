// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlaylist.hpp"

SLdrPlaylist::SLdrPlaylist() {}

SLdrPlaylist::~SLdrPlaylist() {}

void SLdrPlaylist::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrPlaylist::Load(SLdrPlaylist& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xefd8d539:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlaylist::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xefd8d539:
      NScriptLoader::AddListSize< SLdrPlaylistActions >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPlaylist::DeepCopyTo(const SLdrPlaylist& from, SLdrPlaylist& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrPlaylist SLdrPlaylist::MakeCopy(const SLdrPlaylist& from) {
  SLdrPlaylist copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrPlaylist);
