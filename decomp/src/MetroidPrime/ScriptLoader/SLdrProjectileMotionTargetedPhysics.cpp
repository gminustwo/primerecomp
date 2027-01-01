// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionTargetedPhysics.hpp"

SLdrProjectileMotionTargetedPhysics::SLdrProjectileMotionTargetedPhysics()
: x10_()
, xa0_(CVector3f(0.0f, 0.0f, 1.0f))
, mProjectilePhysicsTargetType(ELdrProjectilePhysicsTargetType(1))
, mPredictionTime(0.0f)
, mProjectilePhysicsTargetCalculatedValue(ELdrProjectilePhysicsTargetCalculatedValue(2))
, xd0_(55.0f)
, xd4_(1e+01f)
, xd8_(3.0f)
, xdc_(0.0f)
, xe0_(5e+01f)
, mMultiShotSpacing(1.5f)
, mMinHorizontalDistance(3.0f)
, mMaxHorizontalDistance(15.0f)
, mMinVerticalDistance(-3.0f)
, mMaxVerticalDistance(15.0f)
, mMinDistance(3.0f)
, mMaxDistance(15.0f)
, x100_(4.0f)
, x104_(6e+01f)
, mUseOriginatorInaccuracy(true)
, mSpreadMultiShot(false)
, mOnlyActiveTargets(false)
, mLimitHorizontalDistance(false)
, mLimitVerticalDistance(false)
, mStopAtTargetDepth(false)
, mIgnoreDepth(false)
, mLimitDistance(false)
, x110_(false)
, x111_(false)
, x112_(false) {}

SLdrProjectileMotionTargetedPhysics::~SLdrProjectileMotionTargetedPhysics() {}

ETypedefInterfaceType SLdrProjectileMotionTargetedPhysics::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x346ed8ef); }

void SLdrProjectileMotionTargetedPhysics::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProjectileMotionTargetedPhysics::Clone() const {
  rstl::ncrc_ptr< SLdrProjectileMotionTargetedPhysics > copy = rstl::make_ncrc_ptr< SLdrProjectileMotionTargetedPhysics >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProjectileMotionTargetedPhysics::Load(SLdrProjectileMotionTargetedPhysics& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3af9a7f1:
      SLdrProjectileMotionCommonData::Load(to.mProjectileMotionCommonData, in, context);
      break;
    case 0x35cdc2db:
      to.x10_.AssignFromStream(in, context.GetArena());
      break;
    case 0x47709623:
      to.mAimTargeting = NScriptLoader::LoadTypedef< STypedefInterfaceProperties >(in, context);
      break;
    case 0x2b80206c:
      SLdrProjectileConstraints::Load(to.mProjectileConstraints, in, context);
      break;
    case 0xe038f1f7:
      to.xa0_ = CVector3f(in);
      break;
    case 0x4f67baee:
      SLdrCollisionFilters::Load(to.mCollisionFilters, in, context);
      break;
    case 0xcf20f779:
      to.mProjectilePhysicsTargetType = LdrToEnum_ProjectilePhysicsTargetType(in);
      break;
    case 0x1e311363:
      to.mPredictionTime = in.ReadReal32();
      break;
    case 0xe804cc34:
      to.mProjectilePhysicsTargetCalculatedValue = LdrToEnum_ProjectilePhysicsTargetCalculatedValue(in);
      break;
    case 0x4ec84d1b:
      to.xd0_ = in.ReadReal32();
      break;
    case 0x728c37f7:
      to.xd4_ = in.ReadReal32();
      break;
    case 0x9f2cca1c:
      to.xd8_ = in.ReadReal32();
      break;
    case 0x38ff2038:
      to.xdc_ = in.ReadReal32();
      break;
    case 0xb3918fec:
      to.xe0_ = in.ReadReal32();
      break;
    case 0x033502d5:
      to.mMultiShotSpacing = in.ReadReal32();
      break;
    case 0xfcb2f7e3:
      to.mMinHorizontalDistance = in.ReadReal32();
      break;
    case 0x9cc408c6:
      to.mMaxHorizontalDistance = in.ReadReal32();
      break;
    case 0x27ef6261:
      to.mMinVerticalDistance = in.ReadReal32();
      break;
    case 0x66ea0819:
      to.mMaxVerticalDistance = in.ReadReal32();
      break;
    case 0x6c6abc25:
      to.mMinDistance = in.ReadReal32();
      break;
    case 0x6fff2fb4:
      to.mMaxDistance = in.ReadReal32();
      break;
    case 0xdd59e501:
      to.x100_ = in.ReadReal32();
      break;
    case 0xd56cc569:
      to.x104_ = in.ReadReal32();
      break;
    case 0x99b91588:
      to.mUseOriginatorInaccuracy = in.ReadBool();
      break;
    case 0xa0dc969d:
      to.mSpreadMultiShot = in.ReadBool();
      break;
    case 0xadcf33ba:
      to.mOnlyActiveTargets = in.ReadBool();
      break;
    case 0x47782505:
      to.mLimitHorizontalDistance = in.ReadBool();
      break;
    case 0x44df472d:
      to.mLimitVerticalDistance = in.ReadBool();
      break;
    case 0x0d085e38:
      to.mStopAtTargetDepth = in.ReadBool();
      break;
    case 0x9e349eae:
      to.mIgnoreDepth = in.ReadBool();
      break;
    case 0x6c50fd67:
      to.mLimitDistance = in.ReadBool();
      break;
    case 0x4a41121b:
      to.x110_ = in.ReadBool();
      break;
    case 0x1d5132d8:
      to.x111_ = in.ReadBool();
      break;
    case 0x8f829850:
      to.x112_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileMotionTargetedPhysics::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3af9a7f1:
      size += SLdrProjectileMotionCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0x35cdc2db:
      size += CDataEnumBitField::CalculateAllocatedMemorySize(in);
      break;
    case 0x47709623:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0x2b80206c:
      size += SLdrProjectileConstraints::CalculateAllocatedMemorySize(in);
      break;
    case 0x4f67baee:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileMotionTargetedPhysics::DeepCopyTo(const SLdrProjectileMotionTargetedPhysics& from, SLdrProjectileMotionTargetedPhysics& to) {
  SLdrProjectileMotionCommonData::DeepCopyTo(from.mProjectileMotionCommonData, to.mProjectileMotionCommonData);
  to.x10_ = from.x10_;
  NScriptLoader::DeepCopy(from.mAimTargeting, to.mAimTargeting);
  SLdrProjectileConstraints::DeepCopyTo(from.mProjectileConstraints, to.mProjectileConstraints);
  to.xa0_ = from.xa0_;
  SLdrCollisionFilters::DeepCopyTo(from.mCollisionFilters, to.mCollisionFilters);
  to.mProjectilePhysicsTargetType = from.mProjectilePhysicsTargetType;
  to.mPredictionTime = from.mPredictionTime;
  to.mProjectilePhysicsTargetCalculatedValue = from.mProjectilePhysicsTargetCalculatedValue;
  to.xd0_ = from.xd0_;
  to.xd4_ = from.xd4_;
  to.xd8_ = from.xd8_;
  to.xdc_ = from.xdc_;
  to.xe0_ = from.xe0_;
  to.mMultiShotSpacing = from.mMultiShotSpacing;
  to.mMinHorizontalDistance = from.mMinHorizontalDistance;
  to.mMaxHorizontalDistance = from.mMaxHorizontalDistance;
  to.mMinVerticalDistance = from.mMinVerticalDistance;
  to.mMaxVerticalDistance = from.mMaxVerticalDistance;
  to.mMinDistance = from.mMinDistance;
  to.mMaxDistance = from.mMaxDistance;
  to.x100_ = from.x100_;
  to.x104_ = from.x104_;
  to.mUseOriginatorInaccuracy = from.mUseOriginatorInaccuracy;
  to.mSpreadMultiShot = from.mSpreadMultiShot;
  to.mOnlyActiveTargets = from.mOnlyActiveTargets;
  to.mLimitHorizontalDistance = from.mLimitHorizontalDistance;
  to.mLimitVerticalDistance = from.mLimitVerticalDistance;
  to.mStopAtTargetDepth = from.mStopAtTargetDepth;
  to.mIgnoreDepth = from.mIgnoreDepth;
  to.mLimitDistance = from.mLimitDistance;
  to.x110_ = from.x110_;
  to.x111_ = from.x111_;
  to.x112_ = from.x112_;
}

SLdrProjectileMotionTargetedPhysics SLdrProjectileMotionTargetedPhysics::MakeCopy(const SLdrProjectileMotionTargetedPhysics& from) {
  SLdrProjectileMotionTargetedPhysics copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProjectileMotionTargetedPhysics);
