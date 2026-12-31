// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlags7_MP1Typedef.hpp"

SLdrFlags7_MP1Typedef::SLdrFlags7_MP1Typedef()
: x0_(true)
, x1_(true)
, x2_(false)
, x3_(false)
, x4_(false)
, x5_(false)
, x6_(false)
, x7_(false)
, x8_(false)
, x9_(false)
, xa_(false)
, xb_(false)
, xc_(false)
, xd_(false)
, xe_(false)
, xf_(false)
, x10_(false) {}

SLdrFlags7_MP1Typedef::~SLdrFlags7_MP1Typedef() {}

void SLdrFlags7_MP1Typedef::Load(SLdrFlags7_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x87ebe06a:
      to.x0_ = in.ReadBool();
      break;
    case 0x6b5ab1c0:
      to.x1_ = in.ReadBool();
      break;
    case 0x166abaee:
      to.x2_ = in.ReadBool();
      break;
    case 0x498c6fb7:
      to.x3_ = in.ReadBool();
      break;
    case 0x746357a9:
      to.x4_ = in.ReadBool();
      break;
    case 0x46f06e03:
      to.x5_ = in.ReadBool();
      break;
    case 0xd945d6ef:
      to.x6_ = in.ReadBool();
      break;
    case 0xc2151fa8:
      to.x7_ = in.ReadBool();
      break;
    case 0x9b050b21:
      to.x8_ = in.ReadBool();
      break;
    case 0x5503bd51:
      to.x9_ = in.ReadBool();
      break;
    case 0x51c172c7:
      to.xa_ = in.ReadBool();
      break;
    case 0xa90f3292:
      to.xb_ = in.ReadBool();
      break;
    case 0xcc82ff59:
      to.xc_ = in.ReadBool();
      break;
    case 0xdd7c1156:
      to.xd_ = in.ReadBool();
      break;
    case 0x42a04df3:
      to.xe_ = in.ReadBool();
      break;
    case 0x6bd41948:
      to.xf_ = in.ReadBool();
      break;
    case 0xd1a59cbe:
      to.x10_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlags7_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlags7_MP1Typedef::DeepCopyTo(const SLdrFlags7_MP1Typedef& from, SLdrFlags7_MP1Typedef& to) {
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
}

SLdrFlags7_MP1Typedef SLdrFlags7_MP1Typedef::MakeCopy(const SLdrFlags7_MP1Typedef& from) {
  SLdrFlags7_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
