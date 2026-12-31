// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAttackTypePayload.hpp"

SLdrAttackTypePayload::SLdrAttackTypePayload()
: x8_(CDataEnumValue::Invalid()) {}

SLdrAttackTypePayload::~SLdrAttackTypePayload() {}

ETypedefInterfaceType SLdrAttackTypePayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5e7c44c4); }

void SLdrAttackTypePayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAttackTypePayload::Clone() const {
  rstl::ncrc_ptr< SLdrAttackTypePayload > copy = rstl::make_ncrc_ptr< SLdrAttackTypePayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAttackTypePayload::Load(SLdrAttackTypePayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x68181f32:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAttackTypePayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAttackTypePayload::DeepCopyTo(const SLdrAttackTypePayload& from, SLdrAttackTypePayload& to) {
  to.x8_ = from.x8_;
}

SLdrAttackTypePayload SLdrAttackTypePayload::MakeCopy(const SLdrAttackTypePayload& from) {
  SLdrAttackTypePayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAttackTypePayload);
