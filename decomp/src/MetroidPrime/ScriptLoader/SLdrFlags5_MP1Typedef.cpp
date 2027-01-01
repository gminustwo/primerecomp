// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlags5_MP1Typedef.hpp"

SLdrFlags5_MP1Typedef::SLdrFlags5_MP1Typedef()
: x0_(true)
, x1_(false)
, x2_(false)
, x3_(false)
, x4_(false)
, x5_(false)
, x6_(false) {}

SLdrFlags5_MP1Typedef::~SLdrFlags5_MP1Typedef() {}

void SLdrFlags5_MP1Typedef::Load(SLdrFlags5_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfbade76a:
      to.x0_ = in.ReadBool();
      break;
    case 0x748ae17f:
      to.x1_ = in.ReadBool();
      break;
    case 0xbef5feac:
      to.x2_ = in.ReadBool();
      break;
    case 0xb7b4e691:
      to.x3_ = in.ReadBool();
      break;
    case 0x94ee2ed4:
      to.x4_ = in.ReadBool();
      break;
    case 0x45455b6b:
      to.x5_ = in.ReadBool();
      break;
    case 0x6c25bcf1:
      to.x6_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlags5_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFlags5_MP1Typedef::DeepCopyTo(const SLdrFlags5_MP1Typedef& from, SLdrFlags5_MP1Typedef& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
  to.x3_ = from.x3_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
}

SLdrFlags5_MP1Typedef SLdrFlags5_MP1Typedef::MakeCopy(const SLdrFlags5_MP1Typedef& from) {
  SLdrFlags5_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
