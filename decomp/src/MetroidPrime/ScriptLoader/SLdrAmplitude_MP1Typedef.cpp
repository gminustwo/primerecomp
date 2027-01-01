// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAmplitude_MP1Typedef.hpp"

SLdrAmplitude_MP1Typedef::SLdrAmplitude_MP1Typedef()
: mAttackTime(0.0f)
, mSustainTime(0.0f)
, mDuration(0.0f)
, mMagnitude(0.0f) {}

SLdrAmplitude_MP1Typedef::~SLdrAmplitude_MP1Typedef() {}

void SLdrAmplitude_MP1Typedef::Load(SLdrAmplitude_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2a093c38:
      SLdrFlags4_MP1Typedef::Load(to.mFlags4, in, context);
      break;
    case 0xab905608:
      to.mAttackTime = in.ReadReal32();
      break;
    case 0x7d8ce44d:
      to.mSustainTime = in.ReadReal32();
      break;
    case 0x9b64eb25:
      to.mDuration = in.ReadReal32();
      break;
    case 0x9a5faaaa:
      to.mMagnitude = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAmplitude_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2a093c38:
      size += SLdrFlags4_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAmplitude_MP1Typedef::DeepCopyTo(const SLdrAmplitude_MP1Typedef& from, SLdrAmplitude_MP1Typedef& to) {
  SLdrFlags4_MP1Typedef::DeepCopyTo(from.mFlags4, to.mFlags4);
  to.mAttackTime = from.mAttackTime;
  to.mSustainTime = from.mSustainTime;
  to.mDuration = from.mDuration;
  to.mMagnitude = from.mMagnitude;
}

SLdrAmplitude_MP1Typedef SLdrAmplitude_MP1Typedef::MakeCopy(const SLdrAmplitude_MP1Typedef& from) {
  SLdrAmplitude_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
