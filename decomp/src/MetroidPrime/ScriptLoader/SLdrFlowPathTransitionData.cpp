// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlowPathTransitionData.hpp"

SLdrFlowPathTransitionData::SLdrFlowPathTransitionData()
: x0_(1.0f)
, x4_(1e+01f)
, x8_(12.0f)
, xc_(12.0f) {}

SLdrFlowPathTransitionData::~SLdrFlowPathTransitionData() {}

void SLdrFlowPathTransitionData::Load(SLdrFlowPathTransitionData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2cd542cb:
      to.x0_ = in.ReadReal32();
      break;
    case 0xc929e9c9:
      to.x4_ = in.ReadReal32();
      break;
    case 0x0c5b9fb8:
      to.x8_ = in.ReadReal32();
      break;
    case 0x83915aef:
      to.xc_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlowPathTransitionData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlowPathTransitionData::DeepCopyTo(const SLdrFlowPathTransitionData& from, SLdrFlowPathTransitionData& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
}

SLdrFlowPathTransitionData SLdrFlowPathTransitionData::MakeCopy(const SLdrFlowPathTransitionData& from) {
  SLdrFlowPathTransitionData copy;
  DeepCopyTo(from, copy);
  return copy;
}
