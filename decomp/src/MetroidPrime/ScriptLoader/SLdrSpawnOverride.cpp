// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSpawnOverride.hpp"

SLdrSpawnOverride::SLdrSpawnOverride()
: x0_(25.0f)
, x4_(1e+02f)
, x8_(5.0f)
, xc_(15.0f)
, x10_(2e+02f)
, x14_(5e+01f)
, x18_(1e+02f)
, x1c_(1e+01f)
, x20_(2e+01f)
, x24_(true)
, x25_(true)
, x26_(false)
, x27_(true)
, x28_(true)
, x29_(true)
, x2a_(true)
, x2b_(true) {}

SLdrSpawnOverride::~SLdrSpawnOverride() {}

void SLdrSpawnOverride::Load(SLdrSpawnOverride& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7b2c3b21:
      to.x0_ = in.ReadReal32();
      break;
    case 0xe2f60e33:
      to.x4_ = in.ReadReal32();
      break;
    case 0x40977674:
      to.x8_ = in.ReadReal32();
      break;
    case 0xc730b3df:
      to.xc_ = in.ReadReal32();
      break;
    case 0x870fa6b7:
      to.x10_ = in.ReadReal32();
      break;
    case 0x2e827341:
      to.x14_ = in.ReadReal32();
      break;
    case 0x7cdb2e30:
      to.x18_ = in.ReadReal32();
      break;
    case 0x7c60e137:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x8638bab2:
      to.x20_ = in.ReadReal32();
      break;
    case 0x15b0c853:
      to.x24_ = in.ReadBool();
      break;
    case 0x96e53d4c:
      to.x25_ = in.ReadBool();
      break;
    case 0x8dd07103:
      to.x26_ = in.ReadBool();
      break;
    case 0x9cd60da5:
      to.x27_ = in.ReadBool();
      break;
    case 0xd5814e74:
      to.x28_ = in.ReadBool();
      break;
    case 0x3cf5ee89:
      to.x29_ = in.ReadBool();
      break;
    case 0x1cde56da:
      to.x2a_ = in.ReadBool();
      break;
    case 0x1ea7e30e:
      to.x2b_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSpawnOverride::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSpawnOverride::DeepCopyTo(const SLdrSpawnOverride& from, SLdrSpawnOverride& to) {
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
  to.x25_ = from.x25_;
  to.x26_ = from.x26_;
  to.x27_ = from.x27_;
  to.x28_ = from.x28_;
  to.x29_ = from.x29_;
  to.x2a_ = from.x2a_;
  to.x2b_ = from.x2b_;
}

SLdrSpawnOverride SLdrSpawnOverride::MakeCopy(const SLdrSpawnOverride& from) {
  SLdrSpawnOverride copy;
  DeepCopyTo(from, copy);
  return copy;
}
