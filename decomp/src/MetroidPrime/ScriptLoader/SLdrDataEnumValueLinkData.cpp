// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueLinkData.hpp"

SLdrDataEnumValueLinkData::SLdrDataEnumValueLinkData()
: x8_(CDataEnumValue::Invalid()) {}

SLdrDataEnumValueLinkData::~SLdrDataEnumValueLinkData() {}

ETypedefInterfaceType SLdrDataEnumValueLinkData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x413f7859); }

void SLdrDataEnumValueLinkData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDataEnumValueLinkData::Clone() const {
  rstl::ncrc_ptr< SLdrDataEnumValueLinkData > copy = rstl::make_ncrc_ptr< SLdrDataEnumValueLinkData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDataEnumValueLinkData::Load(SLdrDataEnumValueLinkData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc3ec1b8f:
      to.x8_ = CDataEnumValue(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDataEnumValueLinkData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDataEnumValueLinkData::DeepCopyTo(const SLdrDataEnumValueLinkData& from, SLdrDataEnumValueLinkData& to) {
  to.x8_ = from.x8_;
}

SLdrDataEnumValueLinkData SLdrDataEnumValueLinkData::MakeCopy(const SLdrDataEnumValueLinkData& from) {
  SLdrDataEnumValueLinkData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDataEnumValueLinkData);
