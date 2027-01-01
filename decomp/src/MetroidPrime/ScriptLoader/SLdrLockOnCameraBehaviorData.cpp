// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLockOnCameraBehaviorData.hpp"

SLdrLockOnCameraBehaviorData::SLdrLockOnCameraBehaviorData()
: mDistance(4.2f)
, mSideOffset(1.05f)
, mHeightOffset(-0.6f)
, mYaw(3.0f)
, mMinPitch(-1e+01f)
, mPitch(-3.0f)
, mMaxPitch(1e+01f)
, mMinScreenHeight(0.2f)
, mMaxScreenHeight(0.75f) {}

SLdrLockOnCameraBehaviorData::~SLdrLockOnCameraBehaviorData() {}

ETypedefInterfaceType SLdrLockOnCameraBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf4d3fb0c); }

void SLdrLockOnCameraBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrLockOnCameraBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrLockOnCameraBehaviorData > copy = rstl::make_ncrc_ptr< SLdrLockOnCameraBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrLockOnCameraBehaviorData::Load(SLdrLockOnCameraBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb9e9ed02:
      to.mDistance = in.ReadReal32();
      break;
    case 0x473f2f05:
      to.mSideOffset = in.ReadReal32();
      break;
    case 0x2c58c823:
      to.mHeightOffset = in.ReadReal32();
      break;
    case 0x9b85df49:
      to.mYaw = in.ReadReal32();
      break;
    case 0x64c0d181:
      to.mMinPitch = in.ReadReal32();
      break;
    case 0x5eab171b:
      to.mPitch = in.ReadReal32();
      break;
    case 0x79e9d3ba:
      to.mMaxPitch = in.ReadReal32();
      break;
    case 0x83fc539b:
      to.mMinScreenHeight = in.ReadReal32();
      break;
    case 0x94351e2f:
      to.mMaxScreenHeight = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLockOnCameraBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLockOnCameraBehaviorData::DeepCopyTo(const SLdrLockOnCameraBehaviorData& from, SLdrLockOnCameraBehaviorData& to) {
  to.mDistance = from.mDistance;
  to.mSideOffset = from.mSideOffset;
  to.mHeightOffset = from.mHeightOffset;
  to.mYaw = from.mYaw;
  to.mMinPitch = from.mMinPitch;
  to.mPitch = from.mPitch;
  to.mMaxPitch = from.mMaxPitch;
  to.mMinScreenHeight = from.mMinScreenHeight;
  to.mMaxScreenHeight = from.mMaxScreenHeight;
}

SLdrLockOnCameraBehaviorData SLdrLockOnCameraBehaviorData::MakeCopy(const SLdrLockOnCameraBehaviorData& from) {
  SLdrLockOnCameraBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrLockOnCameraBehaviorData);
