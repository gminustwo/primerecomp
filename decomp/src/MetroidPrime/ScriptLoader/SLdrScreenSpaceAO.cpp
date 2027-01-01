// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScreenSpaceAO.hpp"

SLdrScreenSpaceAO::SLdrScreenSpaceAO()
: x8_(2.5f)
, xc_(35.0f)
, x10_(0.005f)
, x14_(0.125f)
, x18_(0.1f) {}

SLdrScreenSpaceAO::~SLdrScreenSpaceAO() {}

void SLdrScreenSpaceAO::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrScreenSpaceAO::Load(SLdrScreenSpaceAO& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd5e086a8:
      to.x8_ = in.ReadReal32();
      break;
    case 0x0dfc2eb7:
      to.xc_ = in.ReadReal32();
      break;
    case 0x329e89e8:
      to.x10_ = in.ReadReal32();
      break;
    case 0x6f8e0c7b:
      to.x14_ = in.ReadReal32();
      break;
    case 0x046fd5a1:
      to.x18_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScreenSpaceAO::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScreenSpaceAO::DeepCopyTo(const SLdrScreenSpaceAO& from, SLdrScreenSpaceAO& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
}

SLdrScreenSpaceAO SLdrScreenSpaceAO::MakeCopy(const SLdrScreenSpaceAO& from) {
  SLdrScreenSpaceAO copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrScreenSpaceAO);
