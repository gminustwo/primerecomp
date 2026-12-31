// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAimTargetingMultiTargetCentroid.hpp"

SLdrAimTargetingMultiTargetCentroid::SLdrAimTargetingMultiTargetCentroid()
: mPullBackDistance(0.0f)
, mMaxHeightDifference(3.0f)
, mRadius(1e+01f) {}

SLdrAimTargetingMultiTargetCentroid::~SLdrAimTargetingMultiTargetCentroid() {}

ETypedefInterfaceType SLdrAimTargetingMultiTargetCentroid::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xbcdadc8d); }

void SLdrAimTargetingMultiTargetCentroid::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAimTargetingMultiTargetCentroid::Clone() const {
  rstl::ncrc_ptr< SLdrAimTargetingMultiTargetCentroid > copy = rstl::make_ncrc_ptr< SLdrAimTargetingMultiTargetCentroid >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAimTargetingMultiTargetCentroid::Load(SLdrAimTargetingMultiTargetCentroid& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8dbb6e06:
      SLdrCommonAimTargetingData::Load(to.mCommonAimTargetingData, in, context);
      break;
    case 0x1b88a518:
      to.mPullBackDistance = in.ReadReal32();
      break;
    case 0x78b10a7e:
      to.mMaxHeightDifference = in.ReadReal32();
      break;
    case 0x92684ed9:
      to.mRadius = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAimTargetingMultiTargetCentroid::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8dbb6e06:
      size += SLdrCommonAimTargetingData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAimTargetingMultiTargetCentroid::DeepCopyTo(const SLdrAimTargetingMultiTargetCentroid& from, SLdrAimTargetingMultiTargetCentroid& to) {
  SLdrCommonAimTargetingData::DeepCopyTo(from.mCommonAimTargetingData, to.mCommonAimTargetingData);
  to.mPullBackDistance = from.mPullBackDistance;
  to.mMaxHeightDifference = from.mMaxHeightDifference;
  to.mRadius = from.mRadius;
}

SLdrAimTargetingMultiTargetCentroid SLdrAimTargetingMultiTargetCentroid::MakeCopy(const SLdrAimTargetingMultiTargetCentroid& from) {
  SLdrAimTargetingMultiTargetCentroid copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAimTargetingMultiTargetCentroid);
