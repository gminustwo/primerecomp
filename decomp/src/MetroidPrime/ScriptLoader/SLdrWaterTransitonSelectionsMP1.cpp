// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterTransitonSelectionsMP1.hpp"

SLdrWaterTransitonSelectionsMP1::SLdrWaterTransitonSelectionsMP1()
: x0_(false)
, x1_(false) {}

SLdrWaterTransitonSelectionsMP1::~SLdrWaterTransitonSelectionsMP1() {}

void SLdrWaterTransitonSelectionsMP1::Load(SLdrWaterTransitonSelectionsMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x953858f6:
      to.x0_ = in.ReadBool();
      break;
    case 0xf8895dd1:
      to.x1_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterTransitonSelectionsMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaterTransitonSelectionsMP1::DeepCopyTo(const SLdrWaterTransitonSelectionsMP1& from, SLdrWaterTransitonSelectionsMP1& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
}

SLdrWaterTransitonSelectionsMP1 SLdrWaterTransitonSelectionsMP1::MakeCopy(const SLdrWaterTransitonSelectionsMP1& from) {
  SLdrWaterTransitonSelectionsMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}
