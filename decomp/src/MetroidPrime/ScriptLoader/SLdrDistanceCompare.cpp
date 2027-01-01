// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDistanceCompare.hpp"

SLdrDistanceCompare::SLdrDistanceCompare()
: mDistanceCompareAxis(ELdrDistanceCompareAxis(0))
, xc_(ELdrDistanceCompareObjectType(0))
, x10_(ELdrDistanceCompareObjectType(1))
, x14_(ELdrDistanceCompareDistanceType(0))
, x18_(0)
, x1c_(ELdrDistanceCompareDistanceType(0))
, x20_(0.0f) {}

SLdrDistanceCompare::~SLdrDistanceCompare() {}

void SLdrDistanceCompare::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDistanceCompare::Load(SLdrDistanceCompare& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xda6bc002:
      to.mDistanceCompareAxis = LdrToEnum_DistanceCompareAxis(in);
      break;
    case 0x3ef0cb2c:
      to.xc_ = LdrToEnum_DistanceCompareObjectType(in);
      break;
    case 0xfcb2f2c3:
      to.x10_ = LdrToEnum_DistanceCompareObjectType(in);
      break;
    case 0xba4c0185:
      to.x14_ = LdrToEnum_DistanceCompareDistanceType(in);
      break;
    case 0xb3175372:
      to.x18_ = in.ReadUint32();
      break;
    case 0xca145f46:
      to.x1c_ = LdrToEnum_DistanceCompareDistanceType(in);
      break;
    case 0xa8021e3b:
      to.x20_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDistanceCompare::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDistanceCompare::DeepCopyTo(const SLdrDistanceCompare& from, SLdrDistanceCompare& to) {
  to.mDistanceCompareAxis = from.mDistanceCompareAxis;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
}

SLdrDistanceCompare SLdrDistanceCompare::MakeCopy(const SLdrDistanceCompare& from) {
  SLdrDistanceCompare copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDistanceCompare);
