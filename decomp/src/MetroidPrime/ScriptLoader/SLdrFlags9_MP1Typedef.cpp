// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlags9_MP1Typedef.hpp"

SLdrFlags9_MP1Typedef::SLdrFlags9_MP1Typedef()
: x0_(true)
, x1_(false)
, x2_(false)
, x3_(false)
, x4_(false)
, x5_(false)
, x6_(false)
, x7_(false)
, x8_(false)
, x9_(true)
, xa_(false)
, xb_(false)
, xc_(true)
, xd_(true)
, xe_(false)
, xf_(false) {}

SLdrFlags9_MP1Typedef::~SLdrFlags9_MP1Typedef() {}

void SLdrFlags9_MP1Typedef::Load(SLdrFlags9_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x28d4fc69:
      to.x0_ = in.ReadBool();
      break;
    case 0x12c9bd84:
      to.x1_ = in.ReadBool();
      break;
    case 0x0b75e3ca:
      to.x2_ = in.ReadBool();
      break;
    case 0x5e8256d7:
      to.x3_ = in.ReadBool();
      break;
    case 0xb340e7d9:
      to.x4_ = in.ReadBool();
      break;
    case 0x86d08267:
      to.x5_ = in.ReadBool();
      break;
    case 0x1059868e:
      to.x6_ = in.ReadBool();
      break;
    case 0x69919e2d:
      to.x7_ = in.ReadBool();
      break;
    case 0xd0ce08ba:
      to.x8_ = in.ReadBool();
      break;
    case 0x3b626e4c:
      to.x9_ = in.ReadBool();
      break;
    case 0xde8e6a23:
      to.xa_ = in.ReadBool();
      break;
    case 0x5870d3a3:
      to.xb_ = in.ReadBool();
      break;
    case 0x6b392195:
      to.xc_ = in.ReadBool();
      break;
    case 0x0052f112:
      to.xd_ = in.ReadBool();
      break;
    case 0xa1fc52ba:
      to.xe_ = in.ReadBool();
      break;
    case 0x9b1dfa9c:
      to.xf_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlags9_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlags9_MP1Typedef::DeepCopyTo(const SLdrFlags9_MP1Typedef& from, SLdrFlags9_MP1Typedef& to) {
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
}

SLdrFlags9_MP1Typedef SLdrFlags9_MP1Typedef::MakeCopy(const SLdrFlags9_MP1Typedef& from) {
  SLdrFlags9_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
