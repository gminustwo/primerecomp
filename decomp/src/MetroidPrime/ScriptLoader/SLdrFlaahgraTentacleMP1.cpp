// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlaahgraTentacleMP1.hpp"

SLdrFlaahgraTentacleMP1::SLdrFlaahgraTentacleMP1() {}

SLdrFlaahgraTentacleMP1::~SLdrFlaahgraTentacleMP1() {}

void SLdrFlaahgraTentacleMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFlaahgraTentacleMP1::Load(SLdrFlaahgraTentacleMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x830490d7:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x2eb27e11:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlaahgraTentacleMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x830490d7:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x2eb27e11:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFlaahgraTentacleMP1::DeepCopyTo(const SLdrFlaahgraTentacleMP1& from, SLdrFlaahgraTentacleMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
}

SLdrFlaahgraTentacleMP1 SLdrFlaahgraTentacleMP1::MakeCopy(const SLdrFlaahgraTentacleMP1& from) {
  SLdrFlaahgraTentacleMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFlaahgraTentacleMP1);
