// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRenderLooseData.hpp"

SLdrRenderLooseData::SLdrRenderLooseData()
: xc0_(CObjectId::Invalid()) {}

SLdrRenderLooseData::~SLdrRenderLooseData() {}

void SLdrRenderLooseData::Load(SLdrRenderLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x20b7ab3f:
      SLdrHeatDistortionLooseData::Load(to.mHeatDistortionLooseData, in, context);
      break;
    case 0x3660e74e:
      SLdrColorBlindLooseData::Load(to.mColorBlindLooseData, in, context);
      break;
    case 0x72737c7d:
      to.xc0_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRenderLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x20b7ab3f:
      size += SLdrHeatDistortionLooseData::CalculateAllocatedMemorySize(in);
      break;
    case 0x3660e74e:
      size += SLdrColorBlindLooseData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRenderLooseData::DeepCopyTo(const SLdrRenderLooseData& from, SLdrRenderLooseData& to) {
  SLdrHeatDistortionLooseData::DeepCopyTo(from.mHeatDistortionLooseData, to.mHeatDistortionLooseData);
  SLdrColorBlindLooseData::DeepCopyTo(from.mColorBlindLooseData, to.mColorBlindLooseData);
  to.xc0_ = from.xc0_;
}

SLdrRenderLooseData SLdrRenderLooseData::MakeCopy(const SLdrRenderLooseData& from) {
  SLdrRenderLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
