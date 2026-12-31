// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGrapplePointMP1.hpp"

SLdrGrapplePointMP1::SLdrGrapplePointMP1() {}

SLdrGrapplePointMP1::~SLdrGrapplePointMP1() {}

void SLdrGrapplePointMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrGrapplePointMP1::Load(SLdrGrapplePointMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x44d4eeca:
      SLdrGrappleInfo_MP1Typedef::Load(to.mGrappleInfo, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGrapplePointMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x44d4eeca:
      size += SLdrGrappleInfo_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrGrapplePointMP1::DeepCopyTo(const SLdrGrapplePointMP1& from, SLdrGrapplePointMP1& to) {
  SLdrGrappleInfo_MP1Typedef::DeepCopyTo(from.mGrappleInfo, to.mGrappleInfo);
}

SLdrGrapplePointMP1 SLdrGrapplePointMP1::MakeCopy(const SLdrGrapplePointMP1& from) {
  SLdrGrapplePointMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrGrapplePointMP1);
