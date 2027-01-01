// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueActionPayload.hpp"

SLdrDataEnumValueActionPayload::SLdrDataEnumValueActionPayload()
: mValue(CDataEnumValue::Invalid()) {}

SLdrDataEnumValueActionPayload::~SLdrDataEnumValueActionPayload() {}

ETypedefInterfaceType SLdrDataEnumValueActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2cef3d77); }

void SLdrDataEnumValueActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDataEnumValueActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrDataEnumValueActionPayload > copy = rstl::make_ncrc_ptr< SLdrDataEnumValueActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDataEnumValueActionPayload::Load(SLdrDataEnumValueActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8db8dd43:
      to.mValue = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDataEnumValueActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDataEnumValueActionPayload::DeepCopyTo(const SLdrDataEnumValueActionPayload& from, SLdrDataEnumValueActionPayload& to) {
  to.mValue = from.mValue;
}

SLdrDataEnumValueActionPayload SLdrDataEnumValueActionPayload::MakeCopy(const SLdrDataEnumValueActionPayload& from) {
  SLdrDataEnumValueActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDataEnumValueActionPayload);
