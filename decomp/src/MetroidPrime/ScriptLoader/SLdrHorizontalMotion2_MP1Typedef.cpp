// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHorizontalMotion2_MP1Typedef.hpp"

SLdrHorizontalMotion2_MP1Typedef::SLdrHorizontalMotion2_MP1Typedef() {}

SLdrHorizontalMotion2_MP1Typedef::~SLdrHorizontalMotion2_MP1Typedef() {}

void SLdrHorizontalMotion2_MP1Typedef::Load(SLdrHorizontalMotion2_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6497a178:
      SLdrFlags3_MP1Typedef::Load(to.mFlags3, in, context);
      break;
    case 0xafff1f2c:
      SLdrAmplitude_MP1Typedef::Load(to.mAM, in, context);
      break;
    case 0x658627f7:
      SLdrAmplitude_MP1Typedef::Load(to.mFM, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHorizontalMotion2_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6497a178:
      size += SLdrFlags3_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xafff1f2c:
      size += SLdrAmplitude_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x658627f7:
      size += SLdrAmplitude_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrHorizontalMotion2_MP1Typedef::DeepCopyTo(const SLdrHorizontalMotion2_MP1Typedef& from, SLdrHorizontalMotion2_MP1Typedef& to) {
  SLdrFlags3_MP1Typedef::DeepCopyTo(from.mFlags3, to.mFlags3);
  SLdrAmplitude_MP1Typedef::DeepCopyTo(from.mAM, to.mAM);
  SLdrAmplitude_MP1Typedef::DeepCopyTo(from.mFM, to.mFM);
}

SLdrHorizontalMotion2_MP1Typedef SLdrHorizontalMotion2_MP1Typedef::MakeCopy(const SLdrHorizontalMotion2_MP1Typedef& from) {
  SLdrHorizontalMotion2_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
