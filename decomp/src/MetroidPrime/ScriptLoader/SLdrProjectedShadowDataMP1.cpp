// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectedShadowDataMP1.hpp"

SLdrProjectedShadowDataMP1::SLdrProjectedShadowDataMP1()
: x0_(256)
, x4_(0.8f) {}

SLdrProjectedShadowDataMP1::~SLdrProjectedShadowDataMP1() {}

void SLdrProjectedShadowDataMP1::Load(SLdrProjectedShadowDataMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6496c677:
      to.x0_ = in.ReadInt32();
      break;
    case 0x3ac546bc:
      to.x4_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectedShadowDataMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrProjectedShadowDataMP1::DeepCopyTo(const SLdrProjectedShadowDataMP1& from, SLdrProjectedShadowDataMP1& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
}

SLdrProjectedShadowDataMP1 SLdrProjectedShadowDataMP1::MakeCopy(const SLdrProjectedShadowDataMP1& from) {
  SLdrProjectedShadowDataMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}
