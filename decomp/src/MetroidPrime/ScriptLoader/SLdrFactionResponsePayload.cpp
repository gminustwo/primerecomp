// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFactionResponsePayload.hpp"

SLdrFactionResponsePayload::SLdrFactionResponsePayload() {}

SLdrFactionResponsePayload::~SLdrFactionResponsePayload() {}

ETypedefInterfaceType SLdrFactionResponsePayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe161f2c2); }

void SLdrFactionResponsePayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFactionResponsePayload::Clone() const {
  rstl::ncrc_ptr< SLdrFactionResponsePayload > copy = rstl::make_ncrc_ptr< SLdrFactionResponsePayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFactionResponsePayload::Load(SLdrFactionResponsePayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5a4ca374:
      SLdrFactionResponse::Load(to.mFactionResponse, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFactionResponsePayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5a4ca374:
      size += SLdrFactionResponse::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFactionResponsePayload::DeepCopyTo(const SLdrFactionResponsePayload& from, SLdrFactionResponsePayload& to) {
  SLdrFactionResponse::DeepCopyTo(from.mFactionResponse, to.mFactionResponse);
}

SLdrFactionResponsePayload SLdrFactionResponsePayload::MakeCopy(const SLdrFactionResponsePayload& from) {
  SLdrFactionResponsePayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFactionResponsePayload);
