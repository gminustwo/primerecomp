// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWaterFlowOverrideParams.hpp"

SLdrWaterFlowOverrideParams::SLdrWaterFlowOverrideParams()
: x0_(CObjectId::Invalid())
, x10_(0.2f)
, x14_(1.0f)
, x18_(6e+01f)
, x1c_(1.0f) {}

SLdrWaterFlowOverrideParams::~SLdrWaterFlowOverrideParams() {}

void SLdrWaterFlowOverrideParams::Load(SLdrWaterFlowOverrideParams& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4d3f5066:
      to.x0_ = CObjectId(in);
      break;
    case 0x149c00cf:
      to.x10_ = in.ReadReal32();
      break;
    case 0x822d7f6a:
      to.x14_ = in.ReadReal32();
      break;
    case 0x8a44dcf3:
      to.x18_ = in.ReadReal32();
      break;
    case 0xf5d8e3a6:
      to.x1c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWaterFlowOverrideParams::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWaterFlowOverrideParams::DeepCopyTo(const SLdrWaterFlowOverrideParams& from, SLdrWaterFlowOverrideParams& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
}

SLdrWaterFlowOverrideParams SLdrWaterFlowOverrideParams::MakeCopy(const SLdrWaterFlowOverrideParams& from) {
  SLdrWaterFlowOverrideParams copy;
  DeepCopyTo(from, copy);
  return copy;
}
