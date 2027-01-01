// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCommonNavigationData.hpp"

SLdrCommonNavigationData::SLdrCommonNavigationData()
: x0_(CDataEnumValue::Invalid())
, x4_(5.0f)
, x8_(2.0f)
, xc_(1.0f)
, x10_(0.3f)
, x14_(5.0f)
, x18_(5.0f)
, x1c_(1.0f)
, x20_(2.5f)
, x24_(0.5f)
, x28_(35.0f)
, x2c_(3.0f)
, x30_(true)
, x31_(true)
, x32_(false) {}

SLdrCommonNavigationData::~SLdrCommonNavigationData() {}

void SLdrCommonNavigationData::Load(SLdrCommonNavigationData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x456a2877:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0xf9ed631d:
      to.x4_ = in.ReadReal32();
      break;
    case 0x070a7c33:
      to.x8_ = in.ReadReal32();
      break;
    case 0x50301a1b:
      to.xc_ = in.ReadReal32();
      break;
    case 0x89b9c505:
      to.x10_ = in.ReadReal32();
      break;
    case 0x3c35c407:
      to.x14_ = in.ReadReal32();
      break;
    case 0xa1f7ade2:
      to.x18_ = in.ReadReal32();
      break;
    case 0x3e0f954b:
      to.x1c_ = in.ReadReal32();
      break;
    case 0xeed9eb4f:
      to.x20_ = in.ReadReal32();
      break;
    case 0xcbf6d932:
      to.x24_ = in.ReadReal32();
      break;
    case 0x9ba3b8a7:
      to.x28_ = in.ReadReal32();
      break;
    case 0xdd8a9ae5:
      to.x2c_ = in.ReadReal32();
      break;
    case 0xeddc9864:
      to.x30_ = in.ReadBool();
      break;
    case 0xe1090677:
      to.x31_ = in.ReadBool();
      break;
    case 0x9f234b48:
      to.x32_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCommonNavigationData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCommonNavigationData::DeepCopyTo(const SLdrCommonNavigationData& from, SLdrCommonNavigationData& to) {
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
  to.x31_ = from.x31_;
  to.x32_ = from.x32_;
}

SLdrCommonNavigationData SLdrCommonNavigationData::MakeCopy(const SLdrCommonNavigationData& from) {
  SLdrCommonNavigationData copy;
  DeepCopyTo(from, copy);
  return copy;
}
