// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPredictivePitchOrientationBehaviorData.hpp"

SLdrPredictivePitchOrientationBehaviorData::SLdrPredictivePitchOrientationBehaviorData()
: mCombatPitch(0.0f)
, mSecondaryTargetPitch(0.0f)
, mMaxSecondaryTargetDistance(2e+01f)
, mKeepOrientation(true) {}

SLdrPredictivePitchOrientationBehaviorData::~SLdrPredictivePitchOrientationBehaviorData() {}

ETypedefInterfaceType SLdrPredictivePitchOrientationBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2582fb17); }

void SLdrPredictivePitchOrientationBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPredictivePitchOrientationBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrPredictivePitchOrientationBehaviorData > copy = rstl::make_ncrc_ptr< SLdrPredictivePitchOrientationBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPredictivePitchOrientationBehaviorData::Load(SLdrPredictivePitchOrientationBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x82c912fe:
      to.mSurfaceSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x898b07bc:
      to.mHeadingSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x6861163d:
      to.mMotionSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x3ac1b234:
      SLdrConvergence::Load(to.mPitchConvergence, in, context);
      break;
    case 0x24e3bedb:
      to.mSpeedSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x1049a046:
      to.mTurnSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x50465eef:
      SLdrConvergence::Load(to.mRateConvergence, in, context);
      break;
    case 0x4c75ce08:
      to.mCombatPitch = in.ReadReal32();
      break;
    case 0x18ea565b:
      to.mSecondaryTargetPitch = in.ReadReal32();
      break;
    case 0x1f1213ae:
      to.mMaxSecondaryTargetDistance = in.ReadReal32();
      break;
    case 0x9bed2ebe:
      to.mKeepOrientation = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPredictivePitchOrientationBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x82c912fe:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x898b07bc:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x6861163d:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x3ac1b234:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x24e3bedb:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x1049a046:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x50465eef:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPredictivePitchOrientationBehaviorData::DeepCopyTo(const SLdrPredictivePitchOrientationBehaviorData& from, SLdrPredictivePitchOrientationBehaviorData& to) {
  to.mSurfaceSpline = from.mSurfaceSpline;
  to.mHeadingSpline = from.mHeadingSpline;
  to.mMotionSpline = from.mMotionSpline;
  SLdrConvergence::DeepCopyTo(from.mPitchConvergence, to.mPitchConvergence);
  to.mSpeedSpline = from.mSpeedSpline;
  to.mTurnSpline = from.mTurnSpline;
  SLdrConvergence::DeepCopyTo(from.mRateConvergence, to.mRateConvergence);
  to.mCombatPitch = from.mCombatPitch;
  to.mSecondaryTargetPitch = from.mSecondaryTargetPitch;
  to.mMaxSecondaryTargetDistance = from.mMaxSecondaryTargetDistance;
  to.mKeepOrientation = from.mKeepOrientation;
}

SLdrPredictivePitchOrientationBehaviorData SLdrPredictivePitchOrientationBehaviorData::MakeCopy(const SLdrPredictivePitchOrientationBehaviorData& from) {
  SLdrPredictivePitchOrientationBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPredictivePitchOrientationBehaviorData);
