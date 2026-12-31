// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorActionPlaylistSequential.hpp"

SLdrActorActionPlaylistSequential::SLdrActorActionPlaylistSequential() {}

SLdrActorActionPlaylistSequential::~SLdrActorActionPlaylistSequential() {}

ETypedefInterfaceType SLdrActorActionPlaylistSequential::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf6715dba); }

void SLdrActorActionPlaylistSequential::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrActorActionPlaylistSequential::Clone() const {
  rstl::ncrc_ptr< SLdrActorActionPlaylistSequential > copy = rstl::make_ncrc_ptr< SLdrActorActionPlaylistSequential >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrActorActionPlaylistSequential::Load(SLdrActorActionPlaylistSequential& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc25e1a9f:
      NScriptLoader::LoadValues(to.mActionIndices, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorActionPlaylistSequential::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc25e1a9f:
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

void SLdrActorActionPlaylistSequential::DeepCopyTo(const SLdrActorActionPlaylistSequential& from, SLdrActorActionPlaylistSequential& to) {
  to.mActionIndices = from.mActionIndices;
}

SLdrActorActionPlaylistSequential SLdrActorActionPlaylistSequential::MakeCopy(const SLdrActorActionPlaylistSequential& from) {
  SLdrActorActionPlaylistSequential copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrActorActionPlaylistSequential);
