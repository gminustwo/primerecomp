// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTryclopsMP1.hpp"

SLdrTryclopsMP1::SLdrTryclopsMP1()
: mSuckForceMultiplier(2e+01f)
, mSuckAngle(45.0f)
, mSuckRange(4.0f)
, mLaunchSpeed(2e+01f) {}

SLdrTryclopsMP1::~SLdrTryclopsMP1() {}

void SLdrTryclopsMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTryclopsMP1::Load(SLdrTryclopsMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa9d90fd0:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0x0e748950:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x168a19c3:
      to.mSuckForceMultiplier = in.ReadReal32();
      break;
    case 0x6c53852d:
      to.mSuckAngle = in.ReadReal32();
      break;
    case 0x81d6ea80:
      to.mSuckRange = in.ReadReal32();
      break;
    case 0xa3bb3ef6:
      to.mLaunchSpeed = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTryclopsMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa9d90fd0:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x0e748950:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTryclopsMP1::DeepCopyTo(const SLdrTryclopsMP1& from, SLdrTryclopsMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mSuckForceMultiplier = from.mSuckForceMultiplier;
  to.mSuckAngle = from.mSuckAngle;
  to.mSuckRange = from.mSuckRange;
  to.mLaunchSpeed = from.mLaunchSpeed;
}

SLdrTryclopsMP1 SLdrTryclopsMP1::MakeCopy(const SLdrTryclopsMP1& from) {
  SLdrTryclopsMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTryclopsMP1);
