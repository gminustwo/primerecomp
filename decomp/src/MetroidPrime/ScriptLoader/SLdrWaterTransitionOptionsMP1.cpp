// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterTransitionOptionsMP1.hpp"

SLdrWaterTransitionOptionsMP1::SLdrWaterTransitionOptionsMP1()
: x0_(false)
, x1_(false)
, x2_(false)
, x3_(false) {}

SLdrWaterTransitionOptionsMP1::~SLdrWaterTransitionOptionsMP1() {}

void SLdrWaterTransitionOptionsMP1::Load(SLdrWaterTransitionOptionsMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x01713d4d:
      to.x0_ = in.ReadBool();
      break;
    case 0x6b0ab413:
      to.x1_ = in.ReadBool();
      break;
    case 0xd6b8bdc7:
      to.x2_ = in.ReadBool();
      break;
    case 0xbcc0c622:
      to.x3_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterTransitionOptionsMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaterTransitionOptionsMP1::DeepCopyTo(const SLdrWaterTransitionOptionsMP1& from, SLdrWaterTransitionOptionsMP1& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
}

SLdrWaterTransitionOptionsMP1 SLdrWaterTransitionOptionsMP1::MakeCopy(const SLdrWaterTransitionOptionsMP1& from) {
  SLdrWaterTransitionOptionsMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}
