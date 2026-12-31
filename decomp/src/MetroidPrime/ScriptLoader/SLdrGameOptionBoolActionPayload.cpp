// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameOptionBoolActionPayload.hpp"

SLdrGameOptionBoolActionPayload::SLdrGameOptionBoolActionPayload()
: x8_(CDataEnumValue::Invalid())
, xc_(false) {}

SLdrGameOptionBoolActionPayload::~SLdrGameOptionBoolActionPayload() {}

ETypedefInterfaceType SLdrGameOptionBoolActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x96a29021); }

void SLdrGameOptionBoolActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGameOptionBoolActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrGameOptionBoolActionPayload > copy = rstl::make_ncrc_ptr< SLdrGameOptionBoolActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGameOptionBoolActionPayload::Load(SLdrGameOptionBoolActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdf9791af:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x8e3c3b32:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameOptionBoolActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameOptionBoolActionPayload::DeepCopyTo(const SLdrGameOptionBoolActionPayload& from, SLdrGameOptionBoolActionPayload& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrGameOptionBoolActionPayload SLdrGameOptionBoolActionPayload::MakeCopy(const SLdrGameOptionBoolActionPayload& from) {
  SLdrGameOptionBoolActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGameOptionBoolActionPayload);
