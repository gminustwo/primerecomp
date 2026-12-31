// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrIceAttackWeights_MP1Typedef.hpp"

SLdrIceAttackWeights_MP1Typedef::SLdrIceAttackWeights_MP1Typedef()
: x0_(0.0f)
, x4_(0.0f)
, x8_(0.0f)
, xc_(0.0f)
, x10_(0.0f)
, x14_(0.0f)
, x18_(0.0f)
, x1c_(0.0f)
, x20_(0.0f)
, x24_(0.0f)
, x28_(0.0f)
, x2c_(0.0f)
, x30_(0.0f)
, x34_(0.0f)
, x38_(true) {}

SLdrIceAttackWeights_MP1Typedef::~SLdrIceAttackWeights_MP1Typedef() {}

void SLdrIceAttackWeights_MP1Typedef::Load(SLdrIceAttackWeights_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x729344b0:
      to.x0_ = in.ReadReal32();
      break;
    case 0xa018c37f:
      to.x4_ = in.ReadReal32();
      break;
    case 0x52d010c1:
      to.x8_ = in.ReadReal32();
      break;
    case 0x0ac60d54:
      to.xc_ = in.ReadReal32();
      break;
    case 0xebb069a5:
      to.x10_ = in.ReadReal32();
      break;
    case 0x6119c923:
      to.x14_ = in.ReadReal32();
      break;
    case 0xa58f5fd1:
      to.x18_ = in.ReadReal32();
      break;
    case 0xdfa6984a:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x0ddc9e94:
      to.x20_ = in.ReadReal32();
      break;
    case 0xb8f04286:
      to.x24_ = in.ReadReal32();
      break;
    case 0x15a96d69:
      to.x28_ = in.ReadReal32();
      break;
    case 0x1f04f619:
      to.x2c_ = in.ReadReal32();
      break;
    case 0xc1a7a9ac:
      to.x30_ = in.ReadReal32();
      break;
    case 0x64dce55e:
      to.x34_ = in.ReadReal32();
      break;
    case 0x60f264e9:
      to.x38_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrIceAttackWeights_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrIceAttackWeights_MP1Typedef::DeepCopyTo(const SLdrIceAttackWeights_MP1Typedef& from, SLdrIceAttackWeights_MP1Typedef& to) {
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
}

SLdrIceAttackWeights_MP1Typedef SLdrIceAttackWeights_MP1Typedef::MakeCopy(const SLdrIceAttackWeights_MP1Typedef& from) {
  SLdrIceAttackWeights_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
