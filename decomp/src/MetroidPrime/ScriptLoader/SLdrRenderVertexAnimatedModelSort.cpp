// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderVertexAnimatedModelSort.hpp"

SLdrRenderVertexAnimatedModelSort::SLdrRenderVertexAnimatedModelSort()
: mWaterSortType(ELdrWaterSortType(0))
, x4_(0)
, x8_(false) {}

SLdrRenderVertexAnimatedModelSort::~SLdrRenderVertexAnimatedModelSort() {}

void SLdrRenderVertexAnimatedModelSort::Load(SLdrRenderVertexAnimatedModelSort& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc1e49804:
      to.mWaterSortType = LdrToEnum_WaterSortType(in);
      break;
    case 0x625356a0:
      to.x4_ = in.ReadUint32();
      break;
    case 0x446f6a74:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderVertexAnimatedModelSort::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRenderVertexAnimatedModelSort::DeepCopyTo(const SLdrRenderVertexAnimatedModelSort& from, SLdrRenderVertexAnimatedModelSort& to) {
  to.mWaterSortType = from.mWaterSortType;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
}

SLdrRenderVertexAnimatedModelSort SLdrRenderVertexAnimatedModelSort::MakeCopy(const SLdrRenderVertexAnimatedModelSort& from) {
  SLdrRenderVertexAnimatedModelSort copy;
  DeepCopyTo(from, copy);
  return copy;
}
