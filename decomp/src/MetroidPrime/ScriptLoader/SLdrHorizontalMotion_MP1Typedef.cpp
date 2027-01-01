// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHorizontalMotion_MP1Typedef.hpp"

SLdrHorizontalMotion_MP1Typedef::SLdrHorizontalMotion_MP1Typedef()
: mUseModulation(false) {}

SLdrHorizontalMotion_MP1Typedef::~SLdrHorizontalMotion_MP1Typedef() {}

void SLdrHorizontalMotion_MP1Typedef::Load(SLdrHorizontalMotion_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf79971b2:
      SLdrAmplitudeEnvelope_MP1Typedef::Load(to.mAM, in, context);
      break;
    case 0x1216d79b:
      SLdrAmplitudeEnvelope_MP1Typedef::Load(to.mFM, in, context);
      break;
    case 0x566c8e9a:
      to.mUseModulation = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHorizontalMotion_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf79971b2:
      size += SLdrAmplitudeEnvelope_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x1216d79b:
      size += SLdrAmplitudeEnvelope_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrHorizontalMotion_MP1Typedef::DeepCopyTo(const SLdrHorizontalMotion_MP1Typedef& from, SLdrHorizontalMotion_MP1Typedef& to) {
  SLdrAmplitudeEnvelope_MP1Typedef::DeepCopyTo(from.mAM, to.mAM);
  SLdrAmplitudeEnvelope_MP1Typedef::DeepCopyTo(from.mFM, to.mFM);
  to.mUseModulation = from.mUseModulation;
}

SLdrHorizontalMotion_MP1Typedef SLdrHorizontalMotion_MP1Typedef::MakeCopy(const SLdrHorizontalMotion_MP1Typedef& from) {
  SLdrHorizontalMotion_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
