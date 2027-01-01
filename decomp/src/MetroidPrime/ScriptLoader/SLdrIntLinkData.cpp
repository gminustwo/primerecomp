// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIntLinkData.hpp"

SLdrIntLinkData::SLdrIntLinkData()
: x8_(0) {}

SLdrIntLinkData::~SLdrIntLinkData() {}

ETypedefInterfaceType SLdrIntLinkData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xfcd32049); }

void SLdrIntLinkData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrIntLinkData::Clone() const {
  rstl::ncrc_ptr< SLdrIntLinkData > copy = rstl::make_ncrc_ptr< SLdrIntLinkData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrIntLinkData::Load(SLdrIntLinkData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0dd3ca35:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIntLinkData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrIntLinkData::DeepCopyTo(const SLdrIntLinkData& from, SLdrIntLinkData& to) {
  to.x8_ = from.x8_;
}

SLdrIntLinkData SLdrIntLinkData::MakeCopy(const SLdrIntLinkData& from) {
  SLdrIntLinkData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrIntLinkData);
