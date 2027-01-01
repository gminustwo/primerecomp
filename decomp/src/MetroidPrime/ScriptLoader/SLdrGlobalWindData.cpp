// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGlobalWindData.hpp"

SLdrGlobalWindData::SLdrGlobalWindData()
: x0_(CVector3f(0.0f, 0.0f, 0.0f))
, x48_(5e+01f)
, mGlobalWindDirection(ELdrGlobalWindDirection(0)) {}

SLdrGlobalWindData::~SLdrGlobalWindData() {}

void SLdrGlobalWindData::Load(SLdrGlobalWindData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb12cf31f:
      to.x0_ = CVector3f(in);
      break;
    case 0xc52cd6bd:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x11c0ba29:
      to.x48_ = in.ReadReal32();
      break;
    case 0xfbb70f91:
      to.mGlobalWindDirection = LdrToEnum_GlobalWindDirection(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGlobalWindData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc52cd6bd:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGlobalWindData::DeepCopyTo(const SLdrGlobalWindData& from, SLdrGlobalWindData& to) {
  to.x0_ = from.x0_;
  to.mSpline = from.mSpline;
  to.x48_ = from.x48_;
  to.mGlobalWindDirection = from.mGlobalWindDirection;
}

SLdrGlobalWindData SLdrGlobalWindData::MakeCopy(const SLdrGlobalWindData& from) {
  SLdrGlobalWindData copy;
  DeepCopyTo(from, copy);
  return copy;
}
