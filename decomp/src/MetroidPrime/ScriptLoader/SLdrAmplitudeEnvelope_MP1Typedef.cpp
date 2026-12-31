// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAmplitudeEnvelope_MP1Typedef.hpp"

SLdrAmplitudeEnvelope_MP1Typedef::SLdrAmplitudeEnvelope_MP1Typedef()
: mAttackTime(0.0f)
, mSustainTime(0.0f)
, mDuration(0.0f)
, mMagnitude(0.0f) {}

SLdrAmplitudeEnvelope_MP1Typedef::~SLdrAmplitudeEnvelope_MP1Typedef() {}

void SLdrAmplitudeEnvelope_MP1Typedef::Load(SLdrAmplitudeEnvelope_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4041d6bd:
      to.mAttackTime = in.ReadReal32();
      break;
    case 0xe8d8a841:
      to.mSustainTime = in.ReadReal32();
      break;
    case 0xf782ceaf:
      to.mDuration = in.ReadReal32();
      break;
    case 0x93b47b83:
      to.mMagnitude = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAmplitudeEnvelope_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAmplitudeEnvelope_MP1Typedef::DeepCopyTo(const SLdrAmplitudeEnvelope_MP1Typedef& from, SLdrAmplitudeEnvelope_MP1Typedef& to) {
  to.mAttackTime = from.mAttackTime;
  to.mSustainTime = from.mSustainTime;
  to.mDuration = from.mDuration;
  to.mMagnitude = from.mMagnitude;
}

SLdrAmplitudeEnvelope_MP1Typedef SLdrAmplitudeEnvelope_MP1Typedef::MakeCopy(const SLdrAmplitudeEnvelope_MP1Typedef& from) {
  SLdrAmplitudeEnvelope_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
