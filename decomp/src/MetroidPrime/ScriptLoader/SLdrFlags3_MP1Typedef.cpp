// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlags3_MP1Typedef.hpp"

SLdrFlags3_MP1Typedef::SLdrFlags3_MP1Typedef()
: x0_(true)
, x1_(false) {}

SLdrFlags3_MP1Typedef::~SLdrFlags3_MP1Typedef() {}

void SLdrFlags3_MP1Typedef::Load(SLdrFlags3_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb445cc60:
      to.x0_ = in.ReadBool();
      break;
    case 0x34381a73:
      to.x1_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlags3_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlags3_MP1Typedef::DeepCopyTo(const SLdrFlags3_MP1Typedef& from, SLdrFlags3_MP1Typedef& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
}

SLdrFlags3_MP1Typedef SLdrFlags3_MP1Typedef::MakeCopy(const SLdrFlags3_MP1Typedef& from) {
  SLdrFlags3_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
