// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRoomResourceLinkData.hpp"

SLdrRoomResourceLinkData::SLdrRoomResourceLinkData()
: x8_(CObjectId::Invalid()) {}

SLdrRoomResourceLinkData::~SLdrRoomResourceLinkData() {}

ETypedefInterfaceType SLdrRoomResourceLinkData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x61eb4904); }

void SLdrRoomResourceLinkData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrRoomResourceLinkData::Clone() const {
  rstl::ncrc_ptr< SLdrRoomResourceLinkData > copy = rstl::make_ncrc_ptr< SLdrRoomResourceLinkData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrRoomResourceLinkData::Load(SLdrRoomResourceLinkData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xec430ca3:
      to.x8_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRoomResourceLinkData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRoomResourceLinkData::DeepCopyTo(const SLdrRoomResourceLinkData& from, SLdrRoomResourceLinkData& to) {
  to.x8_ = from.x8_;
}

SLdrRoomResourceLinkData SLdrRoomResourceLinkData::MakeCopy(const SLdrRoomResourceLinkData& from) {
  SLdrRoomResourceLinkData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrRoomResourceLinkData);
