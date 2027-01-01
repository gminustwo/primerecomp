// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhysicsLandedThisFrameData.hpp"

SLdrPhysicsLandedThisFrameData::SLdrPhysicsLandedThisFrameData()
: mPhysicsLandedThisFrameComparisonType(ELdrPhysicsLandedThisFrameComparisonType(0))
, mFallSpeed(25.0f)
, mCompareFallSpeed(false) {}

SLdrPhysicsLandedThisFrameData::~SLdrPhysicsLandedThisFrameData() {}

void SLdrPhysicsLandedThisFrameData::Load(SLdrPhysicsLandedThisFrameData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x051e189b:
      to.mPhysicsLandedThisFrameComparisonType = LdrToEnum_PhysicsLandedThisFrameComparisonType(in);
      break;
    case 0xdade0289:
      to.mFallSpeed = in.ReadReal32();
      break;
    case 0xcf8826d3:
      to.mCompareFallSpeed = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhysicsLandedThisFrameData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPhysicsLandedThisFrameData::DeepCopyTo(const SLdrPhysicsLandedThisFrameData& from, SLdrPhysicsLandedThisFrameData& to) {
  to.mPhysicsLandedThisFrameComparisonType = from.mPhysicsLandedThisFrameComparisonType;
  to.mFallSpeed = from.mFallSpeed;
  to.mCompareFallSpeed = from.mCompareFallSpeed;
}

SLdrPhysicsLandedThisFrameData SLdrPhysicsLandedThisFrameData::MakeCopy(const SLdrPhysicsLandedThisFrameData& from) {
  SLdrPhysicsLandedThisFrameData copy;
  DeepCopyTo(from, copy);
  return copy;
}
