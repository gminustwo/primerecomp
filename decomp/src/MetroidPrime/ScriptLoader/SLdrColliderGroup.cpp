// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrColliderGroup.hpp"

SLdrColliderGroup::SLdrColliderGroup()
: mColliderCount(1)
, mDistance(1.0f)
, mCastsPerFrame(1)
, mObscuredCount(1)
, mLowerHeightFactor(1.0f)
, mUpperHeightFactor(1.0f) {}

SLdrColliderGroup::~SLdrColliderGroup() {}

void SLdrColliderGroup::Load(SLdrColliderGroup& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x719a8b80:
      to.mColliderCount = in.ReadInt32();
      break;
    case 0x73e259a4:
      to.mDistance = in.ReadReal32();
      break;
    case 0xcfa3efdc:
      to.mCastsPerFrame = in.ReadInt32();
      break;
    case 0xddc0f283:
      to.mObscuredCount = in.ReadInt32();
      break;
    case 0xf2e4e61a:
      to.mLowerHeightFactor = in.ReadReal32();
      break;
    case 0x52a1dc38:
      to.mUpperHeightFactor = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrColliderGroup::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrColliderGroup::DeepCopyTo(const SLdrColliderGroup& from, SLdrColliderGroup& to) {
  to.mColliderCount = from.mColliderCount;
  to.mDistance = from.mDistance;
  to.mCastsPerFrame = from.mCastsPerFrame;
  to.mObscuredCount = from.mObscuredCount;
  to.mLowerHeightFactor = from.mLowerHeightFactor;
  to.mUpperHeightFactor = from.mUpperHeightFactor;
}

SLdrColliderGroup SLdrColliderGroup::MakeCopy(const SLdrColliderGroup& from) {
  SLdrColliderGroup copy;
  DeepCopyTo(from, copy);
  return copy;
}
