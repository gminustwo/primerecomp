// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFogShape.hpp"

SLdrFogShape::SLdrFogShape()
: x8_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, mFogShapeMode(ELdrFogShapeMode(0))
, x13c_(1.0f) {}

SLdrFogShape::~SLdrFogShape() {}

void SLdrFogShape::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFogShape::Load(SLdrFogShape& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3cae9098:
      to.x8_ = CColor4f(in);
      break;
    case 0x8ae56401:
      to.mColorGradient.AssignFromStream(in, context.GetArena());
      break;
    case 0xd70c5c5f:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x7bae46cd:
      to.mFogShapeMode = LdrToEnum_FogShapeMode(in);
      break;
    case 0xe13857c2:
      to.x13c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFogShape::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8ae56401:
      size += CColorGradient::CalculateAllocatedMemorySize(in);
      break;
    case 0xd70c5c5f:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFogShape::DeepCopyTo(const SLdrFogShape& from, SLdrFogShape& to) {
  to.x8_ = from.x8_;
  to.mColorGradient = from.mColorGradient;
  to.mSpline = from.mSpline;
  to.mFogShapeMode = from.mFogShapeMode;
  to.x13c_ = from.x13c_;
}

SLdrFogShape SLdrFogShape::MakeCopy(const SLdrFogShape& from) {
  SLdrFogShape copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFogShape);
