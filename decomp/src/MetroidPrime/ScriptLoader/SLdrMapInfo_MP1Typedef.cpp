// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMapInfo_MP1Typedef.hpp"

SLdrMapInfo_MP1Typedef::SLdrMapInfo_MP1Typedef()
: x0_(CObjectId::Invalid())
, x10_(3)
, x14_(0) {}

SLdrMapInfo_MP1Typedef::~SLdrMapInfo_MP1Typedef() {}

void SLdrMapInfo_MP1Typedef::Load(SLdrMapInfo_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x91a53221:
      to.x0_ = CObjectId(in);
      break;
    case 0x70f8474b:
      to.x10_ = in.ReadInt32();
      break;
    case 0x9caf8d12:
      to.x14_ = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMapInfo_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMapInfo_MP1Typedef::DeepCopyTo(const SLdrMapInfo_MP1Typedef& from, SLdrMapInfo_MP1Typedef& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
}

SLdrMapInfo_MP1Typedef SLdrMapInfo_MP1Typedef::MakeCopy(const SLdrMapInfo_MP1Typedef& from) {
  SLdrMapInfo_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
