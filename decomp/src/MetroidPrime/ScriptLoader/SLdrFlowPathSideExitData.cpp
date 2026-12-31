// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlowPathSideExitData.hpp"

SLdrFlowPathSideExitData::SLdrFlowPathSideExitData()
: x38_(2e+01f)
, x3c_(8e+01f)
, x40_(3e+01f) {}

SLdrFlowPathSideExitData::~SLdrFlowPathSideExitData() {}

void SLdrFlowPathSideExitData::Load(SLdrFlowPathSideExitData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x18f8dca4:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x1da41356:
      to.x38_ = in.ReadReal32();
      break;
    case 0x642f467d:
      to.x3c_ = in.ReadReal32();
      break;
    case 0xc5bde144:
      to.x40_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlowPathSideExitData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x18f8dca4:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFlowPathSideExitData::DeepCopyTo(const SLdrFlowPathSideExitData& from, SLdrFlowPathSideExitData& to) {
  to.mSpline = from.mSpline;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
}

SLdrFlowPathSideExitData SLdrFlowPathSideExitData::MakeCopy(const SLdrFlowPathSideExitData& from) {
  SLdrFlowPathSideExitData copy;
  DeepCopyTo(from, copy);
  return copy;
}
