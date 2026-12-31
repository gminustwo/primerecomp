// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPathFindNavigationParameters.hpp"

SLdrPathFindNavigationParameters::SLdrPathFindNavigationParameters()
: x0_(1.1f)
, x4_(0.6f)
, x8_(6.6f)
, xc_(0.2f)
, x10_(6e+01f)
, x14_(135.0f)
, x18_(3e+01f)
, x1c_(6.0f)
, x20_(0)
, x24_(5.0f)
, x28_(5.0f)
, x2c_(4.0f)
, x30_(2.0f)
, x34_(false)
, x35_(true)
, x36_(false)
, x37_(false)
, x38_(false)
, x39_(false)
, x3a_(true)
, x3b_(true)
, x3c_(false)
, x3d_(true) {}

SLdrPathFindNavigationParameters::~SLdrPathFindNavigationParameters() {}

void SLdrPathFindNavigationParameters::Load(SLdrPathFindNavigationParameters& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5a80271a:
      to.x0_ = in.ReadReal32();
      break;
    case 0xaebef5be:
      to.x4_ = in.ReadReal32();
      break;
    case 0x54fdb2e2:
      to.x8_ = in.ReadReal32();
      break;
    case 0x37348b0a:
      to.xc_ = in.ReadReal32();
      break;
    case 0x5cfd618b:
      to.x10_ = in.ReadReal32();
      break;
    case 0x4eb34370:
      to.x14_ = in.ReadReal32();
      break;
    case 0x5b377c99:
      to.x18_ = in.ReadReal32();
      break;
    case 0xf1ce79df:
      to.x1c_ = in.ReadReal32();
      break;
    case 0xf1c0cbb5:
      to.x20_ = in.ReadUint32();
      break;
    case 0x4783b4e7:
      to.x24_ = in.ReadReal32();
      break;
    case 0xf98419d8:
      to.x28_ = in.ReadReal32();
      break;
    case 0xc4e89c50:
      to.x2c_ = in.ReadReal32();
      break;
    case 0x42849a9e:
      to.x30_ = in.ReadReal32();
      break;
    case 0x82e95c83:
      to.x34_ = in.ReadBool();
      break;
    case 0xc2c06af5:
      to.x35_ = in.ReadBool();
      break;
    case 0xa8aca89a:
      to.x36_ = in.ReadBool();
      break;
    case 0x05952a9c:
      to.x37_ = in.ReadBool();
      break;
    case 0x7ed2e974:
      to.x38_ = in.ReadBool();
      break;
    case 0x9912c51d:
      to.x39_ = in.ReadBool();
      break;
    case 0x1845f14a:
      to.x3a_ = in.ReadBool();
      break;
    case 0x9f7547ad:
      to.x3b_ = in.ReadBool();
      break;
    case 0x6d98aafb:
      to.x3c_ = in.ReadBool();
      break;
    case 0x86809a41:
      to.x3d_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPathFindNavigationParameters::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPathFindNavigationParameters::DeepCopyTo(const SLdrPathFindNavigationParameters& from, SLdrPathFindNavigationParameters& to) {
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
  to.x35_ = from.x35_;
  to.x36_ = from.x36_;
  to.x37_ = from.x37_;
  to.x38_ = from.x38_;
  to.x39_ = from.x39_;
  to.x3a_ = from.x3a_;
  to.x3b_ = from.x3b_;
  to.x3c_ = from.x3c_;
  to.x3d_ = from.x3d_;
}

SLdrPathFindNavigationParameters SLdrPathFindNavigationParameters::MakeCopy(const SLdrPathFindNavigationParameters& from) {
  SLdrPathFindNavigationParameters copy;
  DeepCopyTo(from, copy);
  return copy;
}
