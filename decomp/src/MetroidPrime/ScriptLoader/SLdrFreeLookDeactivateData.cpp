// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFreeLookDeactivateData.hpp"

SLdrFreeLookDeactivateData::SLdrFreeLookDeactivateData()
: mAngle(0.0f)
, mCheckBothWays(false) {}

SLdrFreeLookDeactivateData::~SLdrFreeLookDeactivateData() {}

void SLdrFreeLookDeactivateData::Load(SLdrFreeLookDeactivateData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa1660252:
      to.mAngle = in.ReadReal32();
      break;
    case 0x172e39d6:
      to.mCheckBothWays = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFreeLookDeactivateData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFreeLookDeactivateData::DeepCopyTo(const SLdrFreeLookDeactivateData& from, SLdrFreeLookDeactivateData& to) {
  to.mAngle = from.mAngle;
  to.mCheckBothWays = from.mCheckBothWays;
}

SLdrFreeLookDeactivateData SLdrFreeLookDeactivateData::MakeCopy(const SLdrFreeLookDeactivateData& from) {
  SLdrFreeLookDeactivateData copy;
  DeepCopyTo(from, copy);
  return copy;
}
