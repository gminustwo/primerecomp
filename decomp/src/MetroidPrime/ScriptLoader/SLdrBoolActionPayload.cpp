// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"

SLdrBoolActionPayload::SLdrBoolActionPayload()
: x8_(false) {}

SLdrBoolActionPayload::~SLdrBoolActionPayload() {}

ETypedefInterfaceType SLdrBoolActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x3346656e); }

void SLdrBoolActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrBoolActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrBoolActionPayload > copy = rstl::make_ncrc_ptr< SLdrBoolActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrBoolActionPayload::Load(SLdrBoolActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x59a9f78a:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBoolActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBoolActionPayload::DeepCopyTo(const SLdrBoolActionPayload& from, SLdrBoolActionPayload& to) {
  to.x8_ = from.x8_;
}

SLdrBoolActionPayload SLdrBoolActionPayload::MakeCopy(const SLdrBoolActionPayload& from) {
  SLdrBoolActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrBoolActionPayload);
