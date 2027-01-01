// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrObjectIdActionPayload.hpp"

SLdrObjectIdActionPayload::SLdrObjectIdActionPayload()
: x8_(CObjectId::Invalid()) {}

SLdrObjectIdActionPayload::~SLdrObjectIdActionPayload() {}

ETypedefInterfaceType SLdrObjectIdActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x6c4ee3c4); }

void SLdrObjectIdActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrObjectIdActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrObjectIdActionPayload > copy = rstl::make_ncrc_ptr< SLdrObjectIdActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrObjectIdActionPayload::Load(SLdrObjectIdActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd973eb4b:
      to.x8_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrObjectIdActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrObjectIdActionPayload::DeepCopyTo(const SLdrObjectIdActionPayload& from, SLdrObjectIdActionPayload& to) {
  to.x8_ = from.x8_;
}

SLdrObjectIdActionPayload SLdrObjectIdActionPayload::MakeCopy(const SLdrObjectIdActionPayload& from) {
  SLdrObjectIdActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrObjectIdActionPayload);
