// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrUnitVectorPayload.hpp"

SLdrUnitVectorPayload::SLdrUnitVectorPayload()
: x8_(CVector3f(1.0f, 0.0f, 0.0f)) {}

SLdrUnitVectorPayload::~SLdrUnitVectorPayload() {}

ETypedefInterfaceType SLdrUnitVectorPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xaa6c960d); }

void SLdrUnitVectorPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrUnitVectorPayload::Clone() const {
  rstl::ncrc_ptr< SLdrUnitVectorPayload > copy = rstl::make_ncrc_ptr< SLdrUnitVectorPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrUnitVectorPayload::Load(SLdrUnitVectorPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x61611af8:
      to.x8_ = CVector3f(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrUnitVectorPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrUnitVectorPayload::DeepCopyTo(const SLdrUnitVectorPayload& from, SLdrUnitVectorPayload& to) {
  to.x8_ = from.x8_;
}

SLdrUnitVectorPayload SLdrUnitVectorPayload::MakeCopy(const SLdrUnitVectorPayload& from) {
  SLdrUnitVectorPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrUnitVectorPayload);
