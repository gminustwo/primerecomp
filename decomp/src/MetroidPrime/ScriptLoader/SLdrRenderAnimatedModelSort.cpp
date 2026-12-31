// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderAnimatedModelSort.hpp"

SLdrRenderAnimatedModelSort::SLdrRenderAnimatedModelSort()
: mWaterSortType(ELdrWaterSortType(0))
, x4_(0)
, x8_(false) {}

SLdrRenderAnimatedModelSort::~SLdrRenderAnimatedModelSort() {}

void SLdrRenderAnimatedModelSort::Load(SLdrRenderAnimatedModelSort& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2511dbbb:
      to.mWaterSortType = LdrToEnum_WaterSortType(in);
      break;
    case 0xe315aeba:
      to.x4_ = in.ReadUint32();
      break;
    case 0xd355a496:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderAnimatedModelSort::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrRenderAnimatedModelSort::DeepCopyTo(const SLdrRenderAnimatedModelSort& from, SLdrRenderAnimatedModelSort& to) {
  to.mWaterSortType = from.mWaterSortType;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
}

SLdrRenderAnimatedModelSort SLdrRenderAnimatedModelSort::MakeCopy(const SLdrRenderAnimatedModelSort& from) {
  SLdrRenderAnimatedModelSort copy;
  DeepCopyTo(from, copy);
  return copy;
}
