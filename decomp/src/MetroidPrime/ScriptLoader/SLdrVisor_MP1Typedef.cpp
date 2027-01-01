// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrVisor_MP1Typedef.hpp"

SLdrVisor_MP1Typedef::SLdrVisor_MP1Typedef()
: mMask(15)
, x4_(true)
, x5_(false)
, mScanPassthrough(false) {}

SLdrVisor_MP1Typedef::~SLdrVisor_MP1Typedef() {}

void SLdrVisor_MP1Typedef::Load(SLdrVisor_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x528a56a5:
      to.mMask = in.ReadInt32();
      break;
    case 0x82f75015:
      to.x4_ = in.ReadBool();
      break;
    case 0x5149fc12:
      to.x5_ = in.ReadBool();
      break;
    case 0x1382ca50:
      to.mScanPassthrough = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrVisor_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrVisor_MP1Typedef::DeepCopyTo(const SLdrVisor_MP1Typedef& from, SLdrVisor_MP1Typedef& to) {
  to.mMask = from.mMask;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.mScanPassthrough = from.mScanPassthrough;
}

SLdrVisor_MP1Typedef SLdrVisor_MP1Typedef::MakeCopy(const SLdrVisor_MP1Typedef& from) {
  SLdrVisor_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
