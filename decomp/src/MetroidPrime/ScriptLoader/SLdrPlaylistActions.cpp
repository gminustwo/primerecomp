// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPlaylistActions.hpp"

SLdrPlaylistActions::SLdrPlaylistActions()
: x28_(1) {}

SLdrPlaylistActions::~SLdrPlaylistActions() {}

void SLdrPlaylistActions::Load(SLdrPlaylistActions& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdd427cdc:
      NScriptLoader::LoadValues(to.x0_, in, context);
      break;
    case 0xbba645d8:
      to.x28_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPlaylistActions::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdd427cdc:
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

void SLdrPlaylistActions::DeepCopyTo(const SLdrPlaylistActions& from, SLdrPlaylistActions& to) {
  to.x0_ = from.x0_;
  to.x28_ = from.x28_;
}

SLdrPlaylistActions SLdrPlaylistActions::MakeCopy(const SLdrPlaylistActions& from) {
  SLdrPlaylistActions copy;
  DeepCopyTo(from, copy);
  return copy;
}
