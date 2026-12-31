// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"

SLdrIntActionPayload::SLdrIntActionPayload()
: x8_(0) {}

SLdrIntActionPayload::~SLdrIntActionPayload() {}

ETypedefInterfaceType SLdrIntActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xc2add041); }

void SLdrIntActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrIntActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrIntActionPayload > copy = rstl::make_ncrc_ptr< SLdrIntActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrIntActionPayload::Load(SLdrIntActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe845edf4:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIntActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrIntActionPayload::DeepCopyTo(const SLdrIntActionPayload& from, SLdrIntActionPayload& to) {
  to.x8_ = from.x8_;
}

SLdrIntActionPayload SLdrIntActionPayload::MakeCopy(const SLdrIntActionPayload& from) {
  SLdrIntActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrIntActionPayload);
