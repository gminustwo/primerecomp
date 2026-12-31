// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlowPathDebugData.hpp"

SLdrFlowPathDebugData::SLdrFlowPathDebugData()
: x0_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x10_(4e+01f)
, x14_(5.0f)
, x18_(5.0f)
, x1c_(false)
, x1d_(false) {}

SLdrFlowPathDebugData::~SLdrFlowPathDebugData() {}

void SLdrFlowPathDebugData::Load(SLdrFlowPathDebugData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x24882621:
      to.x0_ = CColor4f(in);
      break;
    case 0x68c3f7d9:
      to.x10_ = in.ReadReal32();
      break;
    case 0xb27e125e:
      to.x14_ = in.ReadReal32();
      break;
    case 0x7586f2b5:
      to.x18_ = in.ReadReal32();
      break;
    case 0x567e3218:
      to.x1c_ = in.ReadBool();
      break;
    case 0x9d8fecfd:
      to.x1d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlowPathDebugData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlowPathDebugData::DeepCopyTo(const SLdrFlowPathDebugData& from, SLdrFlowPathDebugData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x1d_ = from.x1d_;
}

SLdrFlowPathDebugData SLdrFlowPathDebugData::MakeCopy(const SLdrFlowPathDebugData& from) {
  SLdrFlowPathDebugData copy;
  DeepCopyTo(from, copy);
  return copy;
}
