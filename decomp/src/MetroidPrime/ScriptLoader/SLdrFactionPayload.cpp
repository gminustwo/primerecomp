// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFactionPayload.hpp"

SLdrFactionPayload::SLdrFactionPayload()
: x8_(CDataEnumValue::Invalid()) {}

SLdrFactionPayload::~SLdrFactionPayload() {}

ETypedefInterfaceType SLdrFactionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe8133192); }

void SLdrFactionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFactionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrFactionPayload > copy = rstl::make_ncrc_ptr< SLdrFactionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFactionPayload::Load(SLdrFactionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x151d2d3a:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFactionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFactionPayload::DeepCopyTo(const SLdrFactionPayload& from, SLdrFactionPayload& to) {
  to.x8_ = from.x8_;
}

SLdrFactionPayload SLdrFactionPayload::MakeCopy(const SLdrFactionPayload& from) {
  SLdrFactionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFactionPayload);
