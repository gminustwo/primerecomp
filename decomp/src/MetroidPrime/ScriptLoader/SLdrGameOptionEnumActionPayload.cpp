// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameOptionEnumActionPayload.hpp"

SLdrGameOptionEnumActionPayload::SLdrGameOptionEnumActionPayload()
: x8_(CDataEnumValue::Invalid())
, xc_(CDataEnumValue::Invalid()) {}

SLdrGameOptionEnumActionPayload::~SLdrGameOptionEnumActionPayload() {}

ETypedefInterfaceType SLdrGameOptionEnumActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf7c47725); }

void SLdrGameOptionEnumActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGameOptionEnumActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrGameOptionEnumActionPayload > copy = rstl::make_ncrc_ptr< SLdrGameOptionEnumActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGameOptionEnumActionPayload::Load(SLdrGameOptionEnumActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x298aae5b:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x9836a8f6:
      to.xc_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameOptionEnumActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameOptionEnumActionPayload::DeepCopyTo(const SLdrGameOptionEnumActionPayload& from, SLdrGameOptionEnumActionPayload& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrGameOptionEnumActionPayload SLdrGameOptionEnumActionPayload::MakeCopy(const SLdrGameOptionEnumActionPayload& from) {
  SLdrGameOptionEnumActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGameOptionEnumActionPayload);
