// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPredictiveYawOrientationBehaviorData.hpp"

SLdrPredictiveYawOrientationBehaviorData::SLdrPredictiveYawOrientationBehaviorData()
: mWhiskerTime(0.15f)
, mMaxWhiskerLength(4.0f)
, mWhiskerRate(5.0f)
, mMinAngle(3e+01f)
, mUseHeading(false) {}

SLdrPredictiveYawOrientationBehaviorData::~SLdrPredictiveYawOrientationBehaviorData() {}

ETypedefInterfaceType SLdrPredictiveYawOrientationBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2a6d92b6); }

void SLdrPredictiveYawOrientationBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPredictiveYawOrientationBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrPredictiveYawOrientationBehaviorData > copy = rstl::make_ncrc_ptr< SLdrPredictiveYawOrientationBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPredictiveYawOrientationBehaviorData::Load(SLdrPredictiveYawOrientationBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x39d706ab:
      SLdrConvergence::Load(to.mYawConvergence, in, context);
      break;
    case 0x11eff218:
      to.mSpeedSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xe2a986ed:
      to.mAngleSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xac8ca578:
      to.mTurnSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x4b0fe867:
      to.mCombatSameSideSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x0da9efa8:
      to.mCombatOtherSideSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x5d762fe9:
      SLdrConvergence::Load(to.mRateConvergence, in, context);
      break;
    case 0x107ea79d:
      to.mWhiskerTime = in.ReadReal32();
      break;
    case 0x345ecc48:
      to.mMaxWhiskerLength = in.ReadReal32();
      break;
    case 0x66fb636c:
      to.mWhiskerRate = in.ReadReal32();
      break;
    case 0x6427fecd:
      to.mMinAngle = in.ReadReal32();
      break;
    case 0x48840daf:
      to.mUseHeading = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPredictiveYawOrientationBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x39d706ab:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x11eff218:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xe2a986ed:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xac8ca578:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x4b0fe867:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x0da9efa8:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x5d762fe9:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPredictiveYawOrientationBehaviorData::DeepCopyTo(const SLdrPredictiveYawOrientationBehaviorData& from, SLdrPredictiveYawOrientationBehaviorData& to) {
  SLdrConvergence::DeepCopyTo(from.mYawConvergence, to.mYawConvergence);
  to.mSpeedSpline = from.mSpeedSpline;
  to.mAngleSpline = from.mAngleSpline;
  to.mTurnSpline = from.mTurnSpline;
  to.mCombatSameSideSpline = from.mCombatSameSideSpline;
  to.mCombatOtherSideSpline = from.mCombatOtherSideSpline;
  SLdrConvergence::DeepCopyTo(from.mRateConvergence, to.mRateConvergence);
  to.mWhiskerTime = from.mWhiskerTime;
  to.mMaxWhiskerLength = from.mMaxWhiskerLength;
  to.mWhiskerRate = from.mWhiskerRate;
  to.mMinAngle = from.mMinAngle;
  to.mUseHeading = from.mUseHeading;
}

SLdrPredictiveYawOrientationBehaviorData SLdrPredictiveYawOrientationBehaviorData::MakeCopy(const SLdrPredictiveYawOrientationBehaviorData& from) {
  SLdrPredictiveYawOrientationBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPredictiveYawOrientationBehaviorData);
