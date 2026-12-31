// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSpawnActionPayload.hpp"

SLdrSpawnActionPayload::SLdrSpawnActionPayload()
: mSpawnType(ELdrSpawnType(0)) {}

SLdrSpawnActionPayload::~SLdrSpawnActionPayload() {}

ETypedefInterfaceType SLdrSpawnActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xfc857869); }

void SLdrSpawnActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSpawnActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrSpawnActionPayload > copy = rstl::make_ncrc_ptr< SLdrSpawnActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSpawnActionPayload::Load(SLdrSpawnActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9c941032:
      to.mSpawnType = LdrToEnum_SpawnType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSpawnActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSpawnActionPayload::DeepCopyTo(const SLdrSpawnActionPayload& from, SLdrSpawnActionPayload& to) {
  to.mSpawnType = from.mSpawnType;
}

SLdrSpawnActionPayload SLdrSpawnActionPayload::MakeCopy(const SLdrSpawnActionPayload& from) {
  SLdrSpawnActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSpawnActionPayload);
