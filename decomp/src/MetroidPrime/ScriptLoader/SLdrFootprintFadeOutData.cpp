// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFootprintFadeOutData.hpp"

SLdrFootprintFadeOutData::SLdrFootprintFadeOutData()
: x0_(3.0f)
, x4_(3.0f) {}

SLdrFootprintFadeOutData::~SLdrFootprintFadeOutData() {}

void SLdrFootprintFadeOutData::Load(SLdrFootprintFadeOutData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x526febbb:
      to.x0_ = in.ReadReal32();
      break;
    case 0xe47c1a82:
      to.x4_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFootprintFadeOutData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFootprintFadeOutData::DeepCopyTo(const SLdrFootprintFadeOutData& from, SLdrFootprintFadeOutData& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
}

SLdrFootprintFadeOutData SLdrFootprintFadeOutData::MakeCopy(const SLdrFootprintFadeOutData& from) {
  SLdrFootprintFadeOutData copy;
  DeepCopyTo(from, copy);
  return copy;
}
