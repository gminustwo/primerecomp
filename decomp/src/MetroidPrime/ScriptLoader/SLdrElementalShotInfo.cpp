// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrElementalShotInfo.hpp"

SLdrElementalShotInfo::SLdrElementalShotInfo()
: x0_(5e+01f)
, mDamageType(ELdrDamageType(1))
, x8_(50) {}

SLdrElementalShotInfo::~SLdrElementalShotInfo() {}

void SLdrElementalShotInfo::Load(SLdrElementalShotInfo& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x35da4973:
      to.x0_ = in.ReadReal32();
      break;
    case 0x70f27079:
      to.mDamageType = LdrToEnum_DamageType(in);
      break;
    case 0x07879055:
      to.x8_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrElementalShotInfo::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrElementalShotInfo::DeepCopyTo(const SLdrElementalShotInfo& from, SLdrElementalShotInfo& to) {
  to.x0_ = from.x0_;
  to.mDamageType = from.mDamageType;
  to.x8_ = from.x8_;
}

SLdrElementalShotInfo SLdrElementalShotInfo::MakeCopy(const SLdrElementalShotInfo& from) {
  SLdrElementalShotInfo copy;
  DeepCopyTo(from, copy);
  return copy;
}
