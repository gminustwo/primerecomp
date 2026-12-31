// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDockMessagePayload.hpp"

SLdrDockMessagePayload::SLdrDockMessagePayload()
: x8_(CDataEnumValue::Invalid()) {}

SLdrDockMessagePayload::~SLdrDockMessagePayload() {}

ETypedefInterfaceType SLdrDockMessagePayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x88717fcd); }

void SLdrDockMessagePayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDockMessagePayload::Clone() const {
  rstl::ncrc_ptr< SLdrDockMessagePayload > copy = rstl::make_ncrc_ptr< SLdrDockMessagePayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDockMessagePayload::Load(SLdrDockMessagePayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb312edd9:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDockMessagePayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDockMessagePayload::DeepCopyTo(const SLdrDockMessagePayload& from, SLdrDockMessagePayload& to) {
  to.x8_ = from.x8_;
}

SLdrDockMessagePayload SLdrDockMessagePayload::MakeCopy(const SLdrDockMessagePayload& from) {
  SLdrDockMessagePayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDockMessagePayload);
