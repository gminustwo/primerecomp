// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"

SLdrRealActionPayload::SLdrRealActionPayload()
: mValue(0.0f) {}

SLdrRealActionPayload::~SLdrRealActionPayload() {}

ETypedefInterfaceType SLdrRealActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2bfd7e9c); }

void SLdrRealActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRealActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrRealActionPayload > copy = rstl::make_ncrc_ptr< SLdrRealActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRealActionPayload::Load(SLdrRealActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf1e379b6:
      to.mValue = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRealActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRealActionPayload::DeepCopyTo(const SLdrRealActionPayload& from, SLdrRealActionPayload& to) {
  to.mValue = from.mValue;
}

SLdrRealActionPayload SLdrRealActionPayload::MakeCopy(const SLdrRealActionPayload& from) {
  SLdrRealActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRealActionPayload);
