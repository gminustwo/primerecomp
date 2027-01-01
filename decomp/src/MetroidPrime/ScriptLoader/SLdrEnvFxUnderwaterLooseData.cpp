// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEnvFxUnderwaterLooseData.hpp"

SLdrEnvFxUnderwaterLooseData::SLdrEnvFxUnderwaterLooseData()
: x0_(CObjectId::Invalid())
, x10_(0.5f)
, x14_(0)
, x18_(35.0f) {}

SLdrEnvFxUnderwaterLooseData::~SLdrEnvFxUnderwaterLooseData() {}

void SLdrEnvFxUnderwaterLooseData::Load(SLdrEnvFxUnderwaterLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa9482995:
      to.x0_ = CObjectId(in);
      break;
    case 0x4ea09a0f:
      to.x10_ = in.ReadReal32();
      break;
    case 0x3acd76e6:
      to.x14_ = in.ReadUint32();
      break;
    case 0x056f251a:
      to.x18_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEnvFxUnderwaterLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrEnvFxUnderwaterLooseData::DeepCopyTo(const SLdrEnvFxUnderwaterLooseData& from, SLdrEnvFxUnderwaterLooseData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
}

SLdrEnvFxUnderwaterLooseData SLdrEnvFxUnderwaterLooseData::MakeCopy(const SLdrEnvFxUnderwaterLooseData& from) {
  SLdrEnvFxUnderwaterLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
