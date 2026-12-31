// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrXRayHintMP1.hpp"

SLdrXRayHintMP1::SLdrXRayHintMP1()
: xc_(999.0f)
, x10_(986.5f)
, x14_(3.45f)
, x18_(0.6f)
, x1c_(1.0f)
, x20_(1.0f)
, x24_(true) {}

SLdrXRayHintMP1::~SLdrXRayHintMP1() {}

void SLdrXRayHintMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrXRayHintMP1::Load(SLdrXRayHintMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x92342f54:
      SLdrGameHintData::Load(to.mGameHintData, in, context);
      break;
    case 0xd38266d6:
      to.xc_ = in.ReadReal32();
      break;
    case 0x44dcdfc1:
      to.x10_ = in.ReadReal32();
      break;
    case 0x9d793dfc:
      to.x14_ = in.ReadReal32();
      break;
    case 0x29dff86b:
      to.x18_ = in.ReadReal32();
      break;
    case 0x43b1760d:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x758849dc:
      to.x20_ = in.ReadReal32();
      break;
    case 0x30d9082c:
      to.x24_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrXRayHintMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x92342f54:
      size += SLdrGameHintData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrXRayHintMP1::DeepCopyTo(const SLdrXRayHintMP1& from, SLdrXRayHintMP1& to) {
  SLdrGameHintData::DeepCopyTo(from.mGameHintData, to.mGameHintData);
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
}

SLdrXRayHintMP1 SLdrXRayHintMP1::MakeCopy(const SLdrXRayHintMP1& from) {
  SLdrXRayHintMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrXRayHintMP1);
