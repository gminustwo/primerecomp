// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGameAreaMemorySetup.hpp"

SLdrGameAreaMemorySetup::SLdrGameAreaMemorySetup()
: x0_(250)
, x4_(0)
, x8_(1)
, xc_(0)
, x10_(1)
, x14_(0)
, x18_(1)
, x1c_(0)
, x20_(1)
, x24_(0)
, x28_(0)
, x2c_(1)
, x30_(0)
, x34_(1)
, x38_(0)
, x3c_(1)
, x40_(0) {}

SLdrGameAreaMemorySetup::~SLdrGameAreaMemorySetup() {}

void SLdrGameAreaMemorySetup::Load(SLdrGameAreaMemorySetup& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4f6bacc0:
      to.x0_ = in.ReadInt32();
      break;
    case 0x565bd39d:
      to.x4_ = in.ReadUint32();
      break;
    case 0x89e8ec98:
      to.x8_ = in.ReadInt32();
      break;
    case 0x41913f3a:
      to.xc_ = in.ReadUint32();
      break;
    case 0x642901fb:
      to.x10_ = in.ReadInt32();
      break;
    case 0x7196d887:
      to.x14_ = in.ReadUint32();
      break;
    case 0x221444da:
      to.x18_ = in.ReadInt32();
      break;
    case 0x1aa0f2e0:
      to.x1c_ = in.ReadUint32();
      break;
    case 0xb5e32851:
      to.x20_ = in.ReadInt32();
      break;
    case 0x4d3f160e:
      to.x24_ = in.ReadUint32();
      break;
    case 0x46eca415:
      to.x28_ = in.ReadUint32();
      break;
    case 0xe8364c0c:
      to.x2c_ = in.ReadInt32();
      break;
    case 0x06c61318:
      to.x30_ = in.ReadUint32();
      break;
    case 0x56b128a2:
      to.x34_ = in.ReadInt32();
      break;
    case 0x9b2bca30:
      to.x38_ = in.ReadUint32();
      break;
    case 0x2beb4973:
      to.x3c_ = in.ReadInt32();
      break;
    case 0xea1f64e3:
      to.x40_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGameAreaMemorySetup::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGameAreaMemorySetup::DeepCopyTo(const SLdrGameAreaMemorySetup& from, SLdrGameAreaMemorySetup& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
}

SLdrGameAreaMemorySetup SLdrGameAreaMemorySetup::MakeCopy(const SLdrGameAreaMemorySetup& from) {
  SLdrGameAreaMemorySetup copy;
  DeepCopyTo(from, copy);
  return copy;
}
