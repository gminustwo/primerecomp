// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDistanceComparePayload.hpp"

SLdrDistanceComparePayload::SLdrDistanceComparePayload()
: x8_(0) {}

SLdrDistanceComparePayload::~SLdrDistanceComparePayload() {}

ETypedefInterfaceType SLdrDistanceComparePayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x541693ac); }

void SLdrDistanceComparePayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDistanceComparePayload::Clone() const {
  rstl::ncrc_ptr< SLdrDistanceComparePayload > copy = rstl::make_ncrc_ptr< SLdrDistanceComparePayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDistanceComparePayload::Load(SLdrDistanceComparePayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x46f14fa4:
      to.x8_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDistanceComparePayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDistanceComparePayload::DeepCopyTo(const SLdrDistanceComparePayload& from, SLdrDistanceComparePayload& to) {
  to.x8_ = from.x8_;
}

SLdrDistanceComparePayload SLdrDistanceComparePayload::MakeCopy(const SLdrDistanceComparePayload& from) {
  SLdrDistanceComparePayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDistanceComparePayload);
