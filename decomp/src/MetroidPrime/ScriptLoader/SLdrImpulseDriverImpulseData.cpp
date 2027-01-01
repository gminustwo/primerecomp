// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrImpulseDriverImpulseData.hpp"

SLdrImpulseDriverImpulseData::SLdrImpulseDriverImpulseData()
: mMaxVelocity(0.0f)
, mAcceleration(0.0f)
, mDuration(0.0f)
, mDeceleration(0.0f)
, mPassiveDeceleration(0.0f)
, mMinVelocity(0.0f) {}

SLdrImpulseDriverImpulseData::~SLdrImpulseDriverImpulseData() {}

void SLdrImpulseDriverImpulseData::Load(SLdrImpulseDriverImpulseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9d46859f:
      to.mMaxVelocity = in.ReadReal32();
      break;
    case 0x2e09f168:
      to.mAcceleration = in.ReadReal32();
      break;
    case 0x12de618f:
      to.mDuration = in.ReadReal32();
      break;
    case 0xc4d6ac6e:
      to.mDeceleration = in.ReadReal32();
      break;
    case 0xf69d34cf:
      to.mPassiveDeceleration = in.ReadReal32();
      break;
    case 0xff8a263c:
      to.mMinVelocity = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrImpulseDriverImpulseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrImpulseDriverImpulseData::DeepCopyTo(const SLdrImpulseDriverImpulseData& from, SLdrImpulseDriverImpulseData& to) {
  to.mMaxVelocity = from.mMaxVelocity;
  to.mAcceleration = from.mAcceleration;
  to.mDuration = from.mDuration;
  to.mDeceleration = from.mDeceleration;
  to.mPassiveDeceleration = from.mPassiveDeceleration;
  to.mMinVelocity = from.mMinVelocity;
}

SLdrImpulseDriverImpulseData SLdrImpulseDriverImpulseData::MakeCopy(const SLdrImpulseDriverImpulseData& from) {
  SLdrImpulseDriverImpulseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
