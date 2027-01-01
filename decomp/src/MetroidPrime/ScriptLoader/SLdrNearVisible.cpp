// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNearVisible.hpp"

SLdrNearVisible::SLdrNearVisible()
: x8_(CVector3f(0.0f, 0.0f, 0.0f))
, x14_(0)
, x18_(0)
, x1c_(0.1f)
, x20_(false)
, x21_(false)
, x22_(false)
, x23_(false)
, x24_(true) {}

SLdrNearVisible::~SLdrNearVisible() {}

void SLdrNearVisible::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrNearVisible::Load(SLdrNearVisible& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf231d2b8:
      to.x8_ = CVector3f(in);
      break;
    case 0x93097b37:
      to.x14_ = in.ReadUint32();
      break;
    case 0xf05753ee:
      to.x18_ = in.ReadUint32();
      break;
    case 0xaa3aca19:
      to.x1c_ = in.ReadReal32();
      break;
    case 0xd0b66aff:
      to.x20_ = in.ReadBool();
      break;
    case 0x56cd7a0b:
      to.x21_ = in.ReadBool();
      break;
    case 0x1b6f41d6:
      to.x22_ = in.ReadBool();
      break;
    case 0x59ee934e:
      to.x23_ = in.ReadBool();
      break;
    case 0x993799e8:
      to.x24_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrNearVisible::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrNearVisible::DeepCopyTo(const SLdrNearVisible& from, SLdrNearVisible& to) {
  to.x8_ = from.x8_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x21_ = from.x21_;
  to.x22_ = from.x22_;
  to.x23_ = from.x23_;
  to.x24_ = from.x24_;
}

SLdrNearVisible SLdrNearVisible::MakeCopy(const SLdrNearVisible& from) {
  SLdrNearVisible copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrNearVisible);
