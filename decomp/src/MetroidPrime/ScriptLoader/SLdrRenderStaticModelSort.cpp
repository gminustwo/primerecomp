// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderStaticModelSort.hpp"

SLdrRenderStaticModelSort::SLdrRenderStaticModelSort()
: mWaterSortType(ELdrWaterSortType(0))
, x4_(0) {}

SLdrRenderStaticModelSort::~SLdrRenderStaticModelSort() {}

void SLdrRenderStaticModelSort::Load(SLdrRenderStaticModelSort& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe3e7ffc0:
      to.mWaterSortType = LdrToEnum_WaterSortType(in);
      break;
    case 0x9f0195e0:
      to.x4_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderStaticModelSort::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRenderStaticModelSort::DeepCopyTo(const SLdrRenderStaticModelSort& from, SLdrRenderStaticModelSort& to) {
  to.mWaterSortType = from.mWaterSortType;
  to.x4_ = from.x4_;
}

SLdrRenderStaticModelSort SLdrRenderStaticModelSort::MakeCopy(const SLdrRenderStaticModelSort& from) {
  SLdrRenderStaticModelSort copy;
  DeepCopyTo(from, copy);
  return copy;
}
