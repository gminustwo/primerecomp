// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIcyMaterialLooseData.hpp"

SLdrIcyMaterialLooseData::SLdrIcyMaterialLooseData()
: x0_(CObjectId::Invalid())
, x10_(CObjectId::Invalid()) {}

SLdrIcyMaterialLooseData::~SLdrIcyMaterialLooseData() {}

void SLdrIcyMaterialLooseData::Load(SLdrIcyMaterialLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8fc08aab:
      to.x0_ = CObjectId(in);
      break;
    case 0xc2347d95:
      to.x10_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIcyMaterialLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrIcyMaterialLooseData::DeepCopyTo(const SLdrIcyMaterialLooseData& from, SLdrIcyMaterialLooseData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
}

SLdrIcyMaterialLooseData SLdrIcyMaterialLooseData::MakeCopy(const SLdrIcyMaterialLooseData& from) {
  SLdrIcyMaterialLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
