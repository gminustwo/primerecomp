// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRumbleActionPayload.hpp"

SLdrRumbleActionPayload::SLdrRumbleActionPayload()
: x8_(CDataEnumValue::Invalid())
, xc_(1.0f) {}

SLdrRumbleActionPayload::~SLdrRumbleActionPayload() {}

ETypedefInterfaceType SLdrRumbleActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xe4d57f9c); }

void SLdrRumbleActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRumbleActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrRumbleActionPayload > copy = rstl::make_ncrc_ptr< SLdrRumbleActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRumbleActionPayload::Load(SLdrRumbleActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc9a3249a:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x35182dbb:
      to.xc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRumbleActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRumbleActionPayload::DeepCopyTo(const SLdrRumbleActionPayload& from, SLdrRumbleActionPayload& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrRumbleActionPayload SLdrRumbleActionPayload::MakeCopy(const SLdrRumbleActionPayload& from) {
  SLdrRumbleActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRumbleActionPayload);
