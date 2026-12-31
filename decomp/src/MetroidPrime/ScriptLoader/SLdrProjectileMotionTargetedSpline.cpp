// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionTargetedSpline.hpp"

SLdrProjectileMotionTargetedSpline::SLdrProjectileMotionTargetedSpline()
: mProjectileSplineTargetType(ELdrProjectileSplineTargetType(1))
, mPredictionTime(0.0f)
, mDuration(3.0f)
, mOnlyActiveTargets(false)
, mAimAtCenter(false) {}

SLdrProjectileMotionTargetedSpline::~SLdrProjectileMotionTargetedSpline() {}

ETypedefInterfaceType SLdrProjectileMotionTargetedSpline::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2bfbe0b6); }

void SLdrProjectileMotionTargetedSpline::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProjectileMotionTargetedSpline::Clone() const {
  rstl::ncrc_ptr< SLdrProjectileMotionTargetedSpline > copy = rstl::make_ncrc_ptr< SLdrProjectileMotionTargetedSpline >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProjectileMotionTargetedSpline::Load(SLdrProjectileMotionTargetedSpline& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd43415b5:
      SLdrProjectileMotionCommonData::Load(to.mProjectileMotionCommonData, in, context);
      break;
    case 0x20a365a5:
      to.mProgressSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xef309c61:
      to.mHeightSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x2f61c44b:
      to.mProjectileSplineTargetType = LdrToEnum_ProjectileSplineTargetType(in);
      break;
    case 0x695fa98e:
      to.mPredictionTime = in.ReadReal32();
      break;
    case 0x70f742fb:
      to.mDuration = in.ReadReal32();
      break;
    case 0x2269c05d:
      to.mOnlyActiveTargets = in.ReadBool();
      break;
    case 0x89b8b5c3:
      to.mAimAtCenter = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileMotionTargetedSpline::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd43415b5:
      size += SLdrProjectileMotionCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0x20a365a5:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xef309c61:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileMotionTargetedSpline::DeepCopyTo(const SLdrProjectileMotionTargetedSpline& from, SLdrProjectileMotionTargetedSpline& to) {
  SLdrProjectileMotionCommonData::DeepCopyTo(from.mProjectileMotionCommonData, to.mProjectileMotionCommonData);
  to.mProgressSpline = from.mProgressSpline;
  to.mHeightSpline = from.mHeightSpline;
  to.mProjectileSplineTargetType = from.mProjectileSplineTargetType;
  to.mPredictionTime = from.mPredictionTime;
  to.mDuration = from.mDuration;
  to.mOnlyActiveTargets = from.mOnlyActiveTargets;
  to.mAimAtCenter = from.mAimAtCenter;
}

SLdrProjectileMotionTargetedSpline SLdrProjectileMotionTargetedSpline::MakeCopy(const SLdrProjectileMotionTargetedSpline& from) {
  SLdrProjectileMotionTargetedSpline copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProjectileMotionTargetedSpline);
