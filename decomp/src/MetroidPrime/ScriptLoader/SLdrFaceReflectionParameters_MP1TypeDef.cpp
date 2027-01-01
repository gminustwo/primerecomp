// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFaceReflectionParameters_MP1TypeDef.hpp"

SLdrFaceReflectionParameters_MP1TypeDef::SLdrFaceReflectionParameters_MP1TypeDef()
: mIntensity(0.0f)
, mMaxDistance(0.0f) {}

SLdrFaceReflectionParameters_MP1TypeDef::~SLdrFaceReflectionParameters_MP1TypeDef() {}

void SLdrFaceReflectionParameters_MP1TypeDef::Load(SLdrFaceReflectionParameters_MP1TypeDef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6376ddae:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x8f95629e:
      to.mIntensity = in.ReadReal32();
      break;
    case 0x4ebf0c38:
      to.mMaxDistance = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFaceReflectionParameters_MP1TypeDef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6376ddae:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFaceReflectionParameters_MP1TypeDef::DeepCopyTo(const SLdrFaceReflectionParameters_MP1TypeDef& from, SLdrFaceReflectionParameters_MP1TypeDef& to) {
  to.mSpline = from.mSpline;
  to.mIntensity = from.mIntensity;
  to.mMaxDistance = from.mMaxDistance;
}

SLdrFaceReflectionParameters_MP1TypeDef SLdrFaceReflectionParameters_MP1TypeDef::MakeCopy(const SLdrFaceReflectionParameters_MP1TypeDef& from) {
  SLdrFaceReflectionParameters_MP1TypeDef copy;
  DeepCopyTo(from, copy);
  return copy;
}
