// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDamageInfoPayload.hpp"

SLdrDamageInfoPayload::SLdrDamageInfoPayload() {}

SLdrDamageInfoPayload::~SLdrDamageInfoPayload() {}

ETypedefInterfaceType SLdrDamageInfoPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x42a85d6f); }

void SLdrDamageInfoPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDamageInfoPayload::Clone() const {
  rstl::ncrc_ptr< SLdrDamageInfoPayload > copy = rstl::make_ncrc_ptr< SLdrDamageInfoPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDamageInfoPayload::Load(SLdrDamageInfoPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0529d2c6:
      SLdrDamageInfo::Load(to.mDamageInfo, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDamageInfoPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0529d2c6:
      size += SLdrDamageInfo::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDamageInfoPayload::DeepCopyTo(const SLdrDamageInfoPayload& from, SLdrDamageInfoPayload& to) {
  SLdrDamageInfo::DeepCopyTo(from.mDamageInfo, to.mDamageInfo);
}

SLdrDamageInfoPayload SLdrDamageInfoPayload::MakeCopy(const SLdrDamageInfoPayload& from) {
  SLdrDamageInfoPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDamageInfoPayload);
