// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlags8_MP1Typedef.hpp"

SLdrFlags8_MP1Typedef::SLdrFlags8_MP1Typedef()
: x0_(true)
, x1_(false)
, x2_(false) {}

SLdrFlags8_MP1Typedef::~SLdrFlags8_MP1Typedef() {}

void SLdrFlags8_MP1Typedef::Load(SLdrFlags8_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0c31abbc:
      to.x0_ = in.ReadBool();
      break;
    case 0x16e53833:
      to.x1_ = in.ReadBool();
      break;
    case 0xe14082b1:
      to.x2_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlags8_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlags8_MP1Typedef::DeepCopyTo(const SLdrFlags8_MP1Typedef& from, SLdrFlags8_MP1Typedef& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
}

SLdrFlags8_MP1Typedef SLdrFlags8_MP1Typedef::MakeCopy(const SLdrFlags8_MP1Typedef& from) {
  SLdrFlags8_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
