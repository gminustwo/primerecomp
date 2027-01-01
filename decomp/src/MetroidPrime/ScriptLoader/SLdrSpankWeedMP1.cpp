// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSpankWeedMP1.hpp"

SLdrSpankWeedMP1::SLdrSpankWeedMP1()
: mMaxDetectionRange(6e+01f)
, mMaxHearingRange(3e+01f)
, mMaxSightRange(15.0f)
, mHideTime(5.0f)
, x310_(true) {}

SLdrSpankWeedMP1::~SLdrSpankWeedMP1() {}

void SLdrSpankWeedMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSpankWeedMP1::Load(SLdrSpankWeedMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5191febb:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xe511e805:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0x15956025:
      to.mMaxDetectionRange = in.ReadReal32();
      break;
    case 0x963f4fd0:
      to.mMaxHearingRange = in.ReadReal32();
      break;
    case 0x3a11b6e0:
      to.mMaxSightRange = in.ReadReal32();
      break;
    case 0xd89ef569:
      to.mHideTime = in.ReadReal32();
      break;
    case 0xd1648f8e:
      to.x310_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSpankWeedMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5191febb:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xe511e805:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrSpankWeedMP1::DeepCopyTo(const SLdrSpankWeedMP1& from, SLdrSpankWeedMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mMaxDetectionRange = from.mMaxDetectionRange;
  to.mMaxHearingRange = from.mMaxHearingRange;
  to.mMaxSightRange = from.mMaxSightRange;
  to.mHideTime = from.mHideTime;
  to.x310_ = from.x310_;
}

SLdrSpankWeedMP1 SLdrSpankWeedMP1::MakeCopy(const SLdrSpankWeedMP1& from) {
  SLdrSpankWeedMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSpankWeedMP1);
