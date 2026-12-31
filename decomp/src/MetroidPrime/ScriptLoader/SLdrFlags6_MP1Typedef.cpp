// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlags6_MP1Typedef.hpp"

SLdrFlags6_MP1Typedef::SLdrFlags6_MP1Typedef()
: x0_(true)
, x1_(false)
, x2_(false)
, x3_(true)
, x4_(false)
, x5_(false)
, x6_(false) {}

SLdrFlags6_MP1Typedef::~SLdrFlags6_MP1Typedef() {}

void SLdrFlags6_MP1Typedef::Load(SLdrFlags6_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5027701e:
      to.x0_ = in.ReadBool();
      break;
    case 0x76970314:
      to.x1_ = in.ReadBool();
      break;
    case 0xd4e904c4:
      to.x2_ = in.ReadBool();
      break;
    case 0xd4a26ab9:
      to.x3_ = in.ReadBool();
      break;
    case 0xf533264a:
      to.x4_ = in.ReadBool();
      break;
    case 0x3a5f2347:
      to.x5_ = in.ReadBool();
      break;
    case 0x098364f7:
      to.x6_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlags6_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlags6_MP1Typedef::DeepCopyTo(const SLdrFlags6_MP1Typedef& from, SLdrFlags6_MP1Typedef& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
}

SLdrFlags6_MP1Typedef SLdrFlags6_MP1Typedef::MakeCopy(const SLdrFlags6_MP1Typedef& from) {
  SLdrFlags6_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
