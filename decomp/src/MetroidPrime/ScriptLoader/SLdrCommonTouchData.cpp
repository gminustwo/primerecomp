// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCommonTouchData.hpp"

SLdrCommonTouchData::SLdrCommonTouchData()
: x0_()
, x68_() {}

SLdrCommonTouchData::~SLdrCommonTouchData() {}

void SLdrCommonTouchData::Load(SLdrCommonTouchData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9b6a8cf2:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0xe757d98c:
      to.x68_.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCommonTouchData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9b6a8cf2:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    case 0xe757d98c:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCommonTouchData::DeepCopyTo(const SLdrCommonTouchData& from, SLdrCommonTouchData& to) {
  to.x0_ = from.x0_;
  to.x68_ = from.x68_;
}

SLdrCommonTouchData SLdrCommonTouchData::MakeCopy(const SLdrCommonTouchData& from) {
  SLdrCommonTouchData copy;
  DeepCopyTo(from, copy);
  return copy;
}
