// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorActionPlaylistConditional.hpp"

SLdrActorActionPlaylistConditional::SLdrActorActionPlaylistConditional() {}

SLdrActorActionPlaylistConditional::~SLdrActorActionPlaylistConditional() {}

ETypedefInterfaceType SLdrActorActionPlaylistConditional::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf5b5ea5b); }

void SLdrActorActionPlaylistConditional::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrActorActionPlaylistConditional::Clone() const {
  rstl::ncrc_ptr< SLdrActorActionPlaylistConditional > copy = rstl::make_ncrc_ptr< SLdrActorActionPlaylistConditional >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrActorActionPlaylistConditional::Load(SLdrActorActionPlaylistConditional& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x69d9e1e7:
      NScriptLoader::LoadStructures(to.mEntries, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorActionPlaylistConditional::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x69d9e1e7:
      NScriptLoader::AddListSize< SLdrActorActionConditionalData >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrActorActionPlaylistConditional::DeepCopyTo(const SLdrActorActionPlaylistConditional& from, SLdrActorActionPlaylistConditional& to) {
  NScriptLoader::DeepCopy(from.mEntries, to.mEntries);
}

SLdrActorActionPlaylistConditional SLdrActorActionPlaylistConditional::MakeCopy(const SLdrActorActionPlaylistConditional& from) {
  SLdrActorActionPlaylistConditional copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrActorActionPlaylistConditional);
