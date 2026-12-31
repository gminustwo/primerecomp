// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraTargetOrientationBehaviorData.hpp"

SLdrCameraTargetOrientationBehaviorData::SLdrCameraTargetOrientationBehaviorData()
: mOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mLocalOffset(true)
, mUseTargetUp(false) {}

SLdrCameraTargetOrientationBehaviorData::~SLdrCameraTargetOrientationBehaviorData() {}

ETypedefInterfaceType SLdrCameraTargetOrientationBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x895340ac); }

void SLdrCameraTargetOrientationBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCameraTargetOrientationBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrCameraTargetOrientationBehaviorData > copy = rstl::make_ncrc_ptr< SLdrCameraTargetOrientationBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCameraTargetOrientationBehaviorData::Load(SLdrCameraTargetOrientationBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x12f82eb1:
      SLdrLookAtOrientation::Load(to.mLookAtOrientation, in, context);
      break;
    case 0xae07f5ca:
      to.mOffset = CVector3f(in);
      break;
    case 0xf900f438:
      to.mLocalOffset = in.ReadBool();
      break;
    case 0x9fb83f8f:
      to.mUseTargetUp = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraTargetOrientationBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x12f82eb1:
      size += SLdrLookAtOrientation::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCameraTargetOrientationBehaviorData::DeepCopyTo(const SLdrCameraTargetOrientationBehaviorData& from, SLdrCameraTargetOrientationBehaviorData& to) {
  SLdrLookAtOrientation::DeepCopyTo(from.mLookAtOrientation, to.mLookAtOrientation);
  to.mOffset = from.mOffset;
  to.mLocalOffset = from.mLocalOffset;
  to.mUseTargetUp = from.mUseTargetUp;
}

SLdrCameraTargetOrientationBehaviorData SLdrCameraTargetOrientationBehaviorData::MakeCopy(const SLdrCameraTargetOrientationBehaviorData& from) {
  SLdrCameraTargetOrientationBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCameraTargetOrientationBehaviorData);
