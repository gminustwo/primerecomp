// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTimeDilationData.hpp"

SLdrTimeDilationData::SLdrTimeDilationData()
: x0_(0.01f)
, x4_(5.0f)
, x8_(0.25f)
, xc_(0.25f) {}

SLdrTimeDilationData::~SLdrTimeDilationData() {}

void SLdrTimeDilationData::Load(SLdrTimeDilationData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6bc11b95:
      to.x0_ = in.ReadReal32();
      break;
    case 0x39ee5217:
      to.x4_ = in.ReadReal32();
      break;
    case 0xa6a8e48e:
      to.x8_ = in.ReadReal32();
      break;
    case 0x6dfd37ba:
      to.xc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTimeDilationData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTimeDilationData::DeepCopyTo(const SLdrTimeDilationData& from, SLdrTimeDilationData& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrTimeDilationData SLdrTimeDilationData::MakeCopy(const SLdrTimeDilationData& from) {
  SLdrTimeDilationData copy;
  DeepCopyTo(from, copy);
  return copy;
}
