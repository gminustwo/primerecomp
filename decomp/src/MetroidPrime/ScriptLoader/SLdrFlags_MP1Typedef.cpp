// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlags_MP1Typedef.hpp"

SLdrFlags_MP1Typedef::SLdrFlags_MP1Typedef()
: x0_(true)
, x1_(false)
, x2_(true)
, x3_(true)
, x4_(true)
, x5_(true)
, x6_(true)
, x7_(false)
, x8_(false)
, x9_(true)
, xa_(false)
, xb_(false)
, xc_(false)
, xd_(false)
, xe_(false)
, xf_(false)
, x10_(false)
, x11_(false)
, x12_(false)
, x13_(false)
, x14_(false)
, x15_(false)
, x16_(false) {}

SLdrFlags_MP1Typedef::~SLdrFlags_MP1Typedef() {}

void SLdrFlags_MP1Typedef::Load(SLdrFlags_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2cc4e2a7:
      to.x0_ = in.ReadBool();
      break;
    case 0x1c3f1308:
      to.x1_ = in.ReadBool();
      break;
    case 0x37136c76:
      to.x2_ = in.ReadBool();
      break;
    case 0xeee2057b:
      to.x3_ = in.ReadBool();
      break;
    case 0xd69ceddf:
      to.x4_ = in.ReadBool();
      break;
    case 0xdc1dc616:
      to.x5_ = in.ReadBool();
      break;
    case 0xac272604:
      to.x6_ = in.ReadBool();
      break;
    case 0x20956254:
      to.x7_ = in.ReadBool();
      break;
    case 0xc4144366:
      to.x8_ = in.ReadBool();
      break;
    case 0x0cd42259:
      to.x9_ = in.ReadBool();
      break;
    case 0x0f166931:
      to.xa_ = in.ReadBool();
      break;
    case 0x8237d520:
      to.xb_ = in.ReadBool();
      break;
    case 0x8151ca53:
      to.xc_ = in.ReadBool();
      break;
    case 0x9a6b86de:
      to.xd_ = in.ReadBool();
      break;
    case 0x30aa2030:
      to.xe_ = in.ReadBool();
      break;
    case 0x20d31a31:
      to.xf_ = in.ReadBool();
      break;
    case 0x625aab64:
      to.x10_ = in.ReadBool();
      break;
    case 0x2108b858:
      to.x11_ = in.ReadBool();
      break;
    case 0x40ad415d:
      to.x12_ = in.ReadBool();
      break;
    case 0xd1c16ba4:
      to.x13_ = in.ReadBool();
      break;
    case 0xaa3b699c:
      to.x14_ = in.ReadBool();
      break;
    case 0x2504096d:
      to.x15_ = in.ReadBool();
      break;
    case 0x2012a886:
      to.x16_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlags_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlags_MP1Typedef::DeepCopyTo(const SLdrFlags_MP1Typedef& from, SLdrFlags_MP1Typedef& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
  to.x7_ = from.x7_;
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
  to.xa_ = from.xa_;
  to.xb_ = from.xb_;
  to.xc_ = from.xc_;
  to.xd_ = from.xd_;
  to.xe_ = from.xe_;
  to.xf_ = from.xf_;
  to.x10_ = from.x10_;
  to.x11_ = from.x11_;
  to.x12_ = from.x12_;
  to.x13_ = from.x13_;
  to.x14_ = from.x14_;
  to.x15_ = from.x15_;
  to.x16_ = from.x16_;
}

SLdrFlags_MP1Typedef SLdrFlags_MP1Typedef::MakeCopy(const SLdrFlags_MP1Typedef& from) {
  SLdrFlags_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
