// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAngleCompareVector.hpp"

SLdrAngleCompareVector::SLdrAngleCompareVector()
: mAngleCompareVectorType(ELdrAngleCompareVectorType(0))
, x4_(ELdrAngleCompareObjectType(0))
, x8_(ELdrAngleCompareObjectType(0)) {}

SLdrAngleCompareVector::~SLdrAngleCompareVector() {}

void SLdrAngleCompareVector::Load(SLdrAngleCompareVector& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7d7da6b8:
      to.mAngleCompareVectorType = LdrToEnum_AngleCompareVectorType(in);
      break;
    case 0xe09d4587:
      to.x4_ = LdrToEnum_AngleCompareObjectType(in);
      break;
    case 0x98aec99c:
      to.x8_ = LdrToEnum_AngleCompareObjectType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAngleCompareVector::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAngleCompareVector::DeepCopyTo(const SLdrAngleCompareVector& from, SLdrAngleCompareVector& to) {
  to.mAngleCompareVectorType = from.mAngleCompareVectorType;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
}

SLdrAngleCompareVector SLdrAngleCompareVector::MakeCopy(const SLdrAngleCompareVector& from) {
  SLdrAngleCompareVector copy;
  DeepCopyTo(from, copy);
  return copy;
}
