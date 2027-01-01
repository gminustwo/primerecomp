// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAdoptCameraStateBehaviorData.hpp"

SLdrAdoptCameraStateBehaviorData::SLdrAdoptCameraStateBehaviorData()
: mOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mMinPitch(0.0f)
, mMaxPitch(0.0f)
, mAdoptPosition(true)
, mLocalOffset(true)
, mAdoptOrientation(true)
, mLimitPitch(false)
, mAdoptFOV(true)
, mAdoptLookAt(true)
, mAdoptClipPlanes(true) {}

SLdrAdoptCameraStateBehaviorData::~SLdrAdoptCameraStateBehaviorData() {}

ETypedefInterfaceType SLdrAdoptCameraStateBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x061b8fb8); }

void SLdrAdoptCameraStateBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAdoptCameraStateBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrAdoptCameraStateBehaviorData > copy = rstl::make_ncrc_ptr< SLdrAdoptCameraStateBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAdoptCameraStateBehaviorData::Load(SLdrAdoptCameraStateBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf1c80675:
      to.mOffset = CVector3f(in);
      break;
    case 0x7227e9a6:
      to.mMinPitch = in.ReadReal32();
      break;
    case 0xc123a2e3:
      to.mMaxPitch = in.ReadReal32();
      break;
    case 0xf95641fd:
      to.mAdoptPosition = in.ReadBool();
      break;
    case 0xc86a685b:
      to.mLocalOffset = in.ReadBool();
      break;
    case 0x29385874:
      to.mAdoptOrientation = in.ReadBool();
      break;
    case 0xb9b25f6a:
      to.mLimitPitch = in.ReadBool();
      break;
    case 0x662b4358:
      to.mAdoptFOV = in.ReadBool();
      break;
    case 0x42621cca:
      to.mAdoptLookAt = in.ReadBool();
      break;
    case 0x10968d26:
      to.mAdoptClipPlanes = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAdoptCameraStateBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAdoptCameraStateBehaviorData::DeepCopyTo(const SLdrAdoptCameraStateBehaviorData& from, SLdrAdoptCameraStateBehaviorData& to) {
  to.mOffset = from.mOffset;
  to.mMinPitch = from.mMinPitch;
  to.mMaxPitch = from.mMaxPitch;
  to.mAdoptPosition = from.mAdoptPosition;
  to.mLocalOffset = from.mLocalOffset;
  to.mAdoptOrientation = from.mAdoptOrientation;
  to.mLimitPitch = from.mLimitPitch;
  to.mAdoptFOV = from.mAdoptFOV;
  to.mAdoptLookAt = from.mAdoptLookAt;
  to.mAdoptClipPlanes = from.mAdoptClipPlanes;
}

SLdrAdoptCameraStateBehaviorData SLdrAdoptCameraStateBehaviorData::MakeCopy(const SLdrAdoptCameraStateBehaviorData& from) {
  SLdrAdoptCameraStateBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAdoptCameraStateBehaviorData);
