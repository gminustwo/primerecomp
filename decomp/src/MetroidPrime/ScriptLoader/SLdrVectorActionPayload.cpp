// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVectorActionPayload.hpp"

SLdrVectorActionPayload::SLdrVectorActionPayload()
: x8_(CVector3f(0.0f, 0.0f, 0.0f)) {}

SLdrVectorActionPayload::~SLdrVectorActionPayload() {}

ETypedefInterfaceType SLdrVectorActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x1072468c); }

void SLdrVectorActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrVectorActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrVectorActionPayload > copy = rstl::make_ncrc_ptr< SLdrVectorActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrVectorActionPayload::Load(SLdrVectorActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc8b0da78:
      to.x8_ = CVector3f(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVectorActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrVectorActionPayload::DeepCopyTo(const SLdrVectorActionPayload& from, SLdrVectorActionPayload& to) {
  to.x8_ = from.x8_;
}

SLdrVectorActionPayload SLdrVectorActionPayload::MakeCopy(const SLdrVectorActionPayload& from) {
  SLdrVectorActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrVectorActionPayload);
