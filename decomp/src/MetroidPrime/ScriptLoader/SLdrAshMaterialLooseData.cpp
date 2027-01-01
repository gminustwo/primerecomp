// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAshMaterialLooseData.hpp"

SLdrAshMaterialLooseData::SLdrAshMaterialLooseData()
: x0_(CObjectId::Invalid()) {}

SLdrAshMaterialLooseData::~SLdrAshMaterialLooseData() {}

void SLdrAshMaterialLooseData::Load(SLdrAshMaterialLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x60c9d469:
      to.x0_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAshMaterialLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAshMaterialLooseData::DeepCopyTo(const SLdrAshMaterialLooseData& from, SLdrAshMaterialLooseData& to) {
  to.x0_ = from.x0_;
}

SLdrAshMaterialLooseData SLdrAshMaterialLooseData::MakeCopy(const SLdrAshMaterialLooseData& from) {
  SLdrAshMaterialLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
