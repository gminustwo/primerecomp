// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWindImpulseDataActionPayload.hpp"

SLdrWindImpulseDataActionPayload::SLdrWindImpulseDataActionPayload() {}

SLdrWindImpulseDataActionPayload::~SLdrWindImpulseDataActionPayload() {}

ETypedefInterfaceType SLdrWindImpulseDataActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x58d3e0a8); }

void SLdrWindImpulseDataActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrWindImpulseDataActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrWindImpulseDataActionPayload > copy = rstl::make_ncrc_ptr< SLdrWindImpulseDataActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrWindImpulseDataActionPayload::Load(SLdrWindImpulseDataActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe478b748:
      SLdrWindImpulseData::Load(to.mWindImpulseData, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWindImpulseDataActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe478b748:
      size += SLdrWindImpulseData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrWindImpulseDataActionPayload::DeepCopyTo(const SLdrWindImpulseDataActionPayload& from, SLdrWindImpulseDataActionPayload& to) {
  SLdrWindImpulseData::DeepCopyTo(from.mWindImpulseData, to.mWindImpulseData);
}

SLdrWindImpulseDataActionPayload SLdrWindImpulseDataActionPayload::MakeCopy(const SLdrWindImpulseDataActionPayload& from) {
  SLdrWindImpulseDataActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrWindImpulseDataActionPayload);
