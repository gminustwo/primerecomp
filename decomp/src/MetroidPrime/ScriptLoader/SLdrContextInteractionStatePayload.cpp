// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrContextInteractionStatePayload.hpp"

SLdrContextInteractionStatePayload::SLdrContextInteractionStatePayload()
: mContextInteractionState(ELdrContextInteractionState(0)) {}

SLdrContextInteractionStatePayload::~SLdrContextInteractionStatePayload() {}

ETypedefInterfaceType SLdrContextInteractionStatePayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x4cb17288); }

void SLdrContextInteractionStatePayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrContextInteractionStatePayload::Clone() const {
  rstl::ncrc_ptr< SLdrContextInteractionStatePayload > copy = rstl::make_ncrc_ptr< SLdrContextInteractionStatePayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrContextInteractionStatePayload::Load(SLdrContextInteractionStatePayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x676ca126:
      to.mContextInteractionState = LdrToEnum_ContextInteractionState(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrContextInteractionStatePayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrContextInteractionStatePayload::DeepCopyTo(const SLdrContextInteractionStatePayload& from, SLdrContextInteractionStatePayload& to) {
  to.mContextInteractionState = from.mContextInteractionState;
}

SLdrContextInteractionStatePayload SLdrContextInteractionStatePayload::MakeCopy(const SLdrContextInteractionStatePayload& from) {
  SLdrContextInteractionStatePayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrContextInteractionStatePayload);
