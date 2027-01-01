// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrColorActionPayload.hpp"

SLdrColorActionPayload::SLdrColorActionPayload()
: x8_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f)) {}

SLdrColorActionPayload::~SLdrColorActionPayload() {}

ETypedefInterfaceType SLdrColorActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x3cd78da5); }

void SLdrColorActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrColorActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrColorActionPayload > copy = rstl::make_ncrc_ptr< SLdrColorActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrColorActionPayload::Load(SLdrColorActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8930fdd5:
      to.x8_ = CColor4f(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrColorActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrColorActionPayload::DeepCopyTo(const SLdrColorActionPayload& from, SLdrColorActionPayload& to) {
  to.x8_ = from.x8_;
}

SLdrColorActionPayload SLdrColorActionPayload::MakeCopy(const SLdrColorActionPayload& from) {
  SLdrColorActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrColorActionPayload);
