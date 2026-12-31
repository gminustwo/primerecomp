// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrColliderPositionBehaviorData.hpp"

SLdrColliderPositionBehaviorData::SLdrColliderPositionBehaviorData()
: mLookAtOffset(CVector3f(0.0f, 0.0f, 0.0f))
, x6c_(0.1f)
, mInitialDistanceFactor(0.25f)
, mObscuredHorizontalFactor(1.5f)
, mObscuredVerticalFactor(1.0f)
, mObscuredTimeScale(1.0f)
, mReturnTimeScale(3.0f)
, mMaxVerticalOffset(4.0f)
, mMaxHorizontalOffset(3.5f)
, mLookAtRingScale(0.25f)
, mLookAtType(ELdrLookAtType(6)) {}

SLdrColliderPositionBehaviorData::~SLdrColliderPositionBehaviorData() {}

ETypedefInterfaceType SLdrColliderPositionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf3657a44); }

void SLdrColliderPositionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrColliderPositionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrColliderPositionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrColliderPositionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrColliderPositionBehaviorData::Load(SLdrColliderPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xaf3d0767:
      NScriptLoader::LoadStructures(to.mColliderGroups, in, context);
      break;
    case 0x0b7b47dc:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0x6fb0b332:
      to.mLookAtOffset = CVector3f(in);
      break;
    case 0x51b478a2:
      to.x6c_ = in.ReadReal32();
      break;
    case 0xd71b0f5b:
      to.mInitialDistanceFactor = in.ReadReal32();
      break;
    case 0x152651ae:
      to.mObscuredHorizontalFactor = in.ReadReal32();
      break;
    case 0x6fee8c1a:
      to.mObscuredVerticalFactor = in.ReadReal32();
      break;
    case 0x8889041d:
      to.mObscuredTimeScale = in.ReadReal32();
      break;
    case 0xb073adbb:
      to.mReturnTimeScale = in.ReadReal32();
      break;
    case 0x8a810578:
      to.mMaxVerticalOffset = in.ReadReal32();
      break;
    case 0x4c916860:
      to.mMaxHorizontalOffset = in.ReadReal32();
      break;
    case 0x91dde0bd:
      to.mLookAtRingScale = in.ReadReal32();
      break;
    case 0xbe42d772:
      to.mLookAtType = LdrToEnum_LookAtType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrColliderPositionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xaf3d0767:
      NScriptLoader::AddListSize< SLdrColliderGroup >(size, in);
      break;
    case 0x0b7b47dc:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrColliderPositionBehaviorData::DeepCopyTo(const SLdrColliderPositionBehaviorData& from, SLdrColliderPositionBehaviorData& to) {
  NScriptLoader::DeepCopy(from.mColliderGroups, to.mColliderGroups);
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  to.mLookAtOffset = from.mLookAtOffset;
  to.x6c_ = from.x6c_;
  to.mInitialDistanceFactor = from.mInitialDistanceFactor;
  to.mObscuredHorizontalFactor = from.mObscuredHorizontalFactor;
  to.mObscuredVerticalFactor = from.mObscuredVerticalFactor;
  to.mObscuredTimeScale = from.mObscuredTimeScale;
  to.mReturnTimeScale = from.mReturnTimeScale;
  to.mMaxVerticalOffset = from.mMaxVerticalOffset;
  to.mMaxHorizontalOffset = from.mMaxHorizontalOffset;
  to.mLookAtRingScale = from.mLookAtRingScale;
  to.mLookAtType = from.mLookAtType;
}

SLdrColliderPositionBehaviorData SLdrColliderPositionBehaviorData::MakeCopy(const SLdrColliderPositionBehaviorData& from) {
  SLdrColliderPositionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrColliderPositionBehaviorData);
