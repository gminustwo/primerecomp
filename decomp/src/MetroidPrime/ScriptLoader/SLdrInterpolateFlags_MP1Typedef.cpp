// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrInterpolateFlags_MP1Typedef.hpp"

SLdrInterpolateFlags_MP1Typedef::SLdrInterpolateFlags_MP1Typedef()
: x0_(true)
, x1_(false)
, x2_(false) {}

SLdrInterpolateFlags_MP1Typedef::~SLdrInterpolateFlags_MP1Typedef() {}

void SLdrInterpolateFlags_MP1Typedef::Load(SLdrInterpolateFlags_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x39502e84:
      to.x0_ = in.ReadBool();
      break;
    case 0xd672619d:
      to.x1_ = in.ReadBool();
      break;
    case 0xca1fb8e8:
      to.x2_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrInterpolateFlags_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrInterpolateFlags_MP1Typedef::DeepCopyTo(const SLdrInterpolateFlags_MP1Typedef& from, SLdrInterpolateFlags_MP1Typedef& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
}

SLdrInterpolateFlags_MP1Typedef SLdrInterpolateFlags_MP1Typedef::MakeCopy(const SLdrInterpolateFlags_MP1Typedef& from) {
  SLdrInterpolateFlags_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
