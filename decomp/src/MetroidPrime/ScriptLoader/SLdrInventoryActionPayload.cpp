// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInventoryActionPayload.hpp"

SLdrInventoryActionPayload::SLdrInventoryActionPayload()
: x8_(CDataEnumValue::Invalid())
, xc_(0) {}

SLdrInventoryActionPayload::~SLdrInventoryActionPayload() {}

ETypedefInterfaceType SLdrInventoryActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xeab00801); }

void SLdrInventoryActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrInventoryActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrInventoryActionPayload > copy = rstl::make_ncrc_ptr< SLdrInventoryActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrInventoryActionPayload::Load(SLdrInventoryActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xab1a3aa5:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0x54f6bbe0:
      to.xc_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrInventoryActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrInventoryActionPayload::DeepCopyTo(const SLdrInventoryActionPayload& from, SLdrInventoryActionPayload& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrInventoryActionPayload SLdrInventoryActionPayload::MakeCopy(const SLdrInventoryActionPayload& from) {
  SLdrInventoryActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrInventoryActionPayload);
