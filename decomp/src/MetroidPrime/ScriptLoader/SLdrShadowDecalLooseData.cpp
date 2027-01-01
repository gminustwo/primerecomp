// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrShadowDecalLooseData.hpp"

SLdrShadowDecalLooseData::SLdrShadowDecalLooseData()
: x0_(CObjectId::Invalid()) {}

SLdrShadowDecalLooseData::~SLdrShadowDecalLooseData() {}

void SLdrShadowDecalLooseData::Load(SLdrShadowDecalLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x423e646b:
      to.x0_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrShadowDecalLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrShadowDecalLooseData::DeepCopyTo(const SLdrShadowDecalLooseData& from, SLdrShadowDecalLooseData& to) {
  to.x0_ = from.x0_;
}

SLdrShadowDecalLooseData SLdrShadowDecalLooseData::MakeCopy(const SLdrShadowDecalLooseData& from) {
  SLdrShadowDecalLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
