// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameOptionRealActionPayload.hpp"

SLdrGameOptionRealActionPayload::SLdrGameOptionRealActionPayload()
: x8_(CDataEnumValue::Invalid())
, xc_(0) {}

SLdrGameOptionRealActionPayload::~SLdrGameOptionRealActionPayload() {}

ETypedefInterfaceType SLdrGameOptionRealActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x266916ca); }

void SLdrGameOptionRealActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGameOptionRealActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrGameOptionRealActionPayload > copy = rstl::make_ncrc_ptr< SLdrGameOptionRealActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGameOptionRealActionPayload::Load(SLdrGameOptionRealActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb737d16b:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x6cc07834:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameOptionRealActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameOptionRealActionPayload::DeepCopyTo(const SLdrGameOptionRealActionPayload& from, SLdrGameOptionRealActionPayload& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrGameOptionRealActionPayload SLdrGameOptionRealActionPayload::MakeCopy(const SLdrGameOptionRealActionPayload& from) {
  SLdrGameOptionRealActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGameOptionRealActionPayload);
