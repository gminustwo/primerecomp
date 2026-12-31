// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRipperMP1.hpp"

SLdrRipperMP1::SLdrRipperMP1()
: x330_(CVector3f(8.0f, 1.75f, 6.0f))
, x33c_(CVector3f(0.0f, 1.0f, 0.0f))
, mFlavor(0) {}

SLdrRipperMP1::~SLdrRipperMP1() {}

void SLdrRipperMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRipperMP1::Load(SLdrRipperMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd3943c88:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x5efd5a3a:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x3a155710:
      SLdrGrappleInfo_MP1Typedef::Load(to.mGrappleInfo, in, context);
      break;
    case 0x8e4c3475:
      to.x330_ = CVector3f(in);
      break;
    case 0x605326bf:
      to.x33c_ = CVector3f(in);
      break;
    case 0x9017f7e4:
      to.mFlavor = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRipperMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd3943c88:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x5efd5a3a:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3a155710:
      size += SLdrGrappleInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRipperMP1::DeepCopyTo(const SLdrRipperMP1& from, SLdrRipperMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  SLdrGrappleInfo_MP1Typedef::DeepCopyTo(from.mGrappleInfo, to.mGrappleInfo);
  to.x330_ = from.x330_;
  to.x33c_ = from.x33c_;
  to.mFlavor = from.mFlavor;
}

SLdrRipperMP1 SLdrRipperMP1::MakeCopy(const SLdrRipperMP1& from) {
  SLdrRipperMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRipperMP1);
