// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptedJumpData.hpp"

SLdrScriptedJumpData::SLdrScriptedJumpData()
: x8_(CDataEnumValue::Invalid())
, xc_(0)
, x10_(2.0f)
, x14_(1.0f) {}

SLdrScriptedJumpData::~SLdrScriptedJumpData() {}

void SLdrScriptedJumpData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrScriptedJumpData::Load(SLdrScriptedJumpData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xace246b2:
      to.x8_ = CDataEnumValue(in);
      break;
    case 0xd2960854:
      to.xc_ = in.ReadUint32();
      break;
    case 0x4db42a5f:
      to.x10_ = in.ReadReal32();
      break;
    case 0x540ed077:
      to.x14_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptedJumpData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptedJumpData::DeepCopyTo(const SLdrScriptedJumpData& from, SLdrScriptedJumpData& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
}

SLdrScriptedJumpData SLdrScriptedJumpData::MakeCopy(const SLdrScriptedJumpData& from) {
  SLdrScriptedJumpData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrScriptedJumpData);
