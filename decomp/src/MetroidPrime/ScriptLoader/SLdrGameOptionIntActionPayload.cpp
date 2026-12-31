// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameOptionIntActionPayload.hpp"

SLdrGameOptionIntActionPayload::SLdrGameOptionIntActionPayload()
: x8_(CDataEnumValue::Invalid())
, xc_(0) {}

SLdrGameOptionIntActionPayload::~SLdrGameOptionIntActionPayload() {}

ETypedefInterfaceType SLdrGameOptionIntActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xac0f7e64); }

void SLdrGameOptionIntActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrGameOptionIntActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrGameOptionIntActionPayload > copy = rstl::make_ncrc_ptr< SLdrGameOptionIntActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrGameOptionIntActionPayload::Load(SLdrGameOptionIntActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5c994903:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x88bcf50b:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameOptionIntActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameOptionIntActionPayload::DeepCopyTo(const SLdrGameOptionIntActionPayload& from, SLdrGameOptionIntActionPayload& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrGameOptionIntActionPayload SLdrGameOptionIntActionPayload::MakeCopy(const SLdrGameOptionIntActionPayload& from) {
  SLdrGameOptionIntActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrGameOptionIntActionPayload);
