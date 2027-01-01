// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhaseDriverLinkData.hpp"

SLdrPhaseDriverLinkData::SLdrPhaseDriverLinkData()
: x8_(CDataEnumValue::Invalid())
, xc_(false) {}

SLdrPhaseDriverLinkData::~SLdrPhaseDriverLinkData() {}

ETypedefInterfaceType SLdrPhaseDriverLinkData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x13e7569a); }

void SLdrPhaseDriverLinkData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPhaseDriverLinkData::Clone() const {
  rstl::ncrc_ptr< SLdrPhaseDriverLinkData > copy = rstl::make_ncrc_ptr< SLdrPhaseDriverLinkData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPhaseDriverLinkData::Load(SLdrPhaseDriverLinkData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbfcb6a63:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0xc62a00c4:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhaseDriverLinkData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPhaseDriverLinkData::DeepCopyTo(const SLdrPhaseDriverLinkData& from, SLdrPhaseDriverLinkData& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrPhaseDriverLinkData SLdrPhaseDriverLinkData::MakeCopy(const SLdrPhaseDriverLinkData& from) {
  SLdrPhaseDriverLinkData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPhaseDriverLinkData);
