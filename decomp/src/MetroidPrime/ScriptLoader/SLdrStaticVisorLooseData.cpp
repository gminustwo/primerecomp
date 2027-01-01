// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrStaticVisorLooseData.hpp"

SLdrStaticVisorLooseData::SLdrStaticVisorLooseData()
: mBarTexture(CObjectId::Invalid())
, mCloudTexture(CObjectId::Invalid()) {}

SLdrStaticVisorLooseData::~SLdrStaticVisorLooseData() {}

void SLdrStaticVisorLooseData::Load(SLdrStaticVisorLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6a9f1754:
      to.mBarTexture = CObjectId(in);
      break;
    case 0xa51f26ee:
      to.mCloudTexture = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrStaticVisorLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrStaticVisorLooseData::DeepCopyTo(const SLdrStaticVisorLooseData& from, SLdrStaticVisorLooseData& to) {
  to.mBarTexture = from.mBarTexture;
  to.mCloudTexture = from.mCloudTexture;
}

SLdrStaticVisorLooseData SLdrStaticVisorLooseData::MakeCopy(const SLdrStaticVisorLooseData& from) {
  SLdrStaticVisorLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
