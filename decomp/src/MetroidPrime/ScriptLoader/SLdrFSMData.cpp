// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFSMData.hpp"

SLdrFSMData::SLdrFSMData()
: x8_(CObjectId::Invalid()) {}

SLdrFSMData::~SLdrFSMData() {}

ETypedefInterfaceType SLdrFSMData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb21e82e4); }

void SLdrFSMData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFSMData::Clone() const {
  rstl::ncrc_ptr< SLdrFSMData > copy = rstl::make_ncrc_ptr< SLdrFSMData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFSMData::Load(SLdrFSMData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x05ae682f:
      to.x8_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFSMData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFSMData::DeepCopyTo(const SLdrFSMData& from, SLdrFSMData& to) {
  to.x8_ = from.x8_;
}

SLdrFSMData SLdrFSMData::MakeCopy(const SLdrFSMData& from) {
  SLdrFSMData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFSMData);
