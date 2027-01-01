// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrWindImpulseData.hpp"

SLdrWindImpulseData::SLdrWindImpulseData()
: x0_(CVector3f(0.0f, 0.0f, 0.0f))
, xc_(CVector3f(1.0f, 1.0f, 1.0f))
, mWindImpulseChannel(ELdrWindImpulseChannel(0))
, x1c_(5e+01f)
, x20_(0.3f)
, x24_(0.7f)
, x28_(0.0f)
, mWindImpulsePosition(ELdrWindImpulsePosition(0))
, x30_(1.0f)
, x34_(2.0f)
, x38_(0.5f)
, x3c_(0.35f)
, x40_(0.4f)
, x44_(false) {}

SLdrWindImpulseData::~SLdrWindImpulseData() {}

void SLdrWindImpulseData::Load(SLdrWindImpulseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x31dd90a0:
      to.x0_ = CVector3f(in);
      break;
    case 0xea2f6ff6:
      to.xc_ = CVector3f(in);
      break;
    case 0x7ec813ca:
      to.mWindImpulseChannel = LdrToEnum_WindImpulseChannel(in);
      break;
    case 0x1c4fdf36:
      to.x1c_ = in.ReadReal32();
      break;
    case 0xc9e8babe:
      to.x20_ = in.ReadReal32();
      break;
    case 0x7b9926ae:
      to.x24_ = in.ReadReal32();
      break;
    case 0x82931bed:
      to.x28_ = in.ReadReal32();
      break;
    case 0x9dd6dca3:
      to.mWindImpulsePosition = LdrToEnum_WindImpulsePosition(in);
      break;
    case 0x2c6c6b8a:
      to.x30_ = in.ReadReal32();
      break;
    case 0x67d13e8a:
      to.x34_ = in.ReadReal32();
      break;
    case 0x6562824b:
      to.x38_ = in.ReadReal32();
      break;
    case 0x8271e644:
      to.x3c_ = in.ReadReal32();
      break;
    case 0xa413add3:
      to.x40_ = in.ReadReal32();
      break;
    case 0x137a7c73:
      to.x44_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrWindImpulseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrWindImpulseData::DeepCopyTo(const SLdrWindImpulseData& from, SLdrWindImpulseData& to) {
  to.x0_ = from.x0_;
  to.xc_ = from.xc_;
  to.mWindImpulseChannel = from.mWindImpulseChannel;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.mWindImpulsePosition = from.mWindImpulsePosition;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
}

SLdrWindImpulseData SLdrWindImpulseData::MakeCopy(const SLdrWindImpulseData& from) {
  SLdrWindImpulseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
