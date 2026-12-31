// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTwk_TBeamData_MP1Typedef.hpp"

SLdrTwk_TBeamData_MP1Typedef::SLdrTwk_TBeamData_MP1Typedef() {}

SLdrTwk_TBeamData_MP1Typedef::~SLdrTwk_TBeamData_MP1Typedef() {}

void SLdrTwk_TBeamData_MP1Typedef::Load(SLdrTwk_TBeamData_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa67b2b5b:
      SLdrTwk_ProjectileEnergyLevel_MP1Typedef::Load(to.mTwk_ProjectileEnergyLevel, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTwk_TBeamData_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa67b2b5b:
      size += SLdrTwk_ProjectileEnergyLevel_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTwk_TBeamData_MP1Typedef::DeepCopyTo(const SLdrTwk_TBeamData_MP1Typedef& from, SLdrTwk_TBeamData_MP1Typedef& to) {
  SLdrTwk_ProjectileEnergyLevel_MP1Typedef::DeepCopyTo(from.mTwk_ProjectileEnergyLevel, to.mTwk_ProjectileEnergyLevel);
}

SLdrTwk_TBeamData_MP1Typedef SLdrTwk_TBeamData_MP1Typedef::MakeCopy(const SLdrTwk_TBeamData_MP1Typedef& from) {
  SLdrTwk_TBeamData_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
