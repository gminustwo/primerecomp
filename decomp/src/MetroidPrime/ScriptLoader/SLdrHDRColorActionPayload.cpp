// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHDRColorActionPayload.hpp"

SLdrHDRColorActionPayload::SLdrHDRColorActionPayload()
: x8_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f)) {}

SLdrHDRColorActionPayload::~SLdrHDRColorActionPayload() {}

ETypedefInterfaceType SLdrHDRColorActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x63ebea0f); }

void SLdrHDRColorActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrHDRColorActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrHDRColorActionPayload > copy = rstl::make_ncrc_ptr< SLdrHDRColorActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrHDRColorActionPayload::Load(SLdrHDRColorActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0834265c:
      to.x8_ = CColor4f(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHDRColorActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHDRColorActionPayload::DeepCopyTo(const SLdrHDRColorActionPayload& from, SLdrHDRColorActionPayload& to) {
  to.x8_ = from.x8_;
}

SLdrHDRColorActionPayload SLdrHDRColorActionPayload::MakeCopy(const SLdrHDRColorActionPayload& from) {
  SLdrHDRColorActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrHDRColorActionPayload);
