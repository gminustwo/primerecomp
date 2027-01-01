// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSetTimeWithOffsetPayload.hpp"

SLdrSetTimeWithOffsetPayload::SLdrSetTimeWithOffsetPayload()
: mSetTimeWithOffsetBase(ELdrSetTimeWithOffsetBase(0))
, xc_(0)
, x10_(false) {}

SLdrSetTimeWithOffsetPayload::~SLdrSetTimeWithOffsetPayload() {}

ETypedefInterfaceType SLdrSetTimeWithOffsetPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x4c298f57); }

void SLdrSetTimeWithOffsetPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSetTimeWithOffsetPayload::Clone() const {
  rstl::ncrc_ptr< SLdrSetTimeWithOffsetPayload > copy = rstl::make_ncrc_ptr< SLdrSetTimeWithOffsetPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSetTimeWithOffsetPayload::Load(SLdrSetTimeWithOffsetPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd61b3c8e:
      to.mSetTimeWithOffsetBase = LdrToEnum_SetTimeWithOffsetBase(in);
      break;
    case 0x9850725f:
      to.xc_ = in.ReadUint32();
      break;
    case 0x25315220:
      to.x10_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSetTimeWithOffsetPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSetTimeWithOffsetPayload::DeepCopyTo(const SLdrSetTimeWithOffsetPayload& from, SLdrSetTimeWithOffsetPayload& to) {
  to.mSetTimeWithOffsetBase = from.mSetTimeWithOffsetBase;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
}

SLdrSetTimeWithOffsetPayload SLdrSetTimeWithOffsetPayload::MakeCopy(const SLdrSetTimeWithOffsetPayload& from) {
  SLdrSetTimeWithOffsetPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSetTimeWithOffsetPayload);
