// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetPositionSplineControl.hpp"

SLdrTargetPositionSplineControl::SLdrTargetPositionSplineControl()
: mTargetOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mSplineTargetType(ELdrSplineTargetType(0))
, mTargetThreshold(0.0f)
, mMaxSpeed(0.0f)
, mPredictionTime(0.0f)
, mLocalOffset(false)
, mKeepHeight(false)
, mAllowInactiveTargets(false)
, mPredictTarget(false)
, mPredictHorizontalOnly(false) {}

SLdrTargetPositionSplineControl::~SLdrTargetPositionSplineControl() {}

ETypedefInterfaceType SLdrTargetPositionSplineControl::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xdb08643d); }

void SLdrTargetPositionSplineControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetPositionSplineControl::Clone() const {
  rstl::ncrc_ptr< SLdrTargetPositionSplineControl > copy = rstl::make_ncrc_ptr< SLdrTargetPositionSplineControl >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetPositionSplineControl::Load(SLdrTargetPositionSplineControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa3bbf278:
      to.mTargetOffset = CVector3f(in);
      break;
    case 0x14d10063:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0x85518af1:
      to.mSplineTargetType = LdrToEnum_SplineTargetType(in);
      break;
    case 0x62529993:
      to.mTargetThreshold = in.ReadReal32();
      break;
    case 0xcfe2cd41:
      to.mMaxSpeed = in.ReadReal32();
      break;
    case 0xb3a600c1:
      to.mPredictionTime = in.ReadReal32();
      break;
    case 0x96110ed0:
      to.mLocalOffset = in.ReadBool();
      break;
    case 0xd1a31b0b:
      to.mKeepHeight = in.ReadBool();
      break;
    case 0x71afe8b6:
      to.mAllowInactiveTargets = in.ReadBool();
      break;
    case 0xd8142cc4:
      to.mPredictTarget = in.ReadBool();
      break;
    case 0xa889e007:
      to.mPredictHorizontalOnly = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetPositionSplineControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x14d10063:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetPositionSplineControl::DeepCopyTo(const SLdrTargetPositionSplineControl& from, SLdrTargetPositionSplineControl& to) {
  to.mTargetOffset = from.mTargetOffset;
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  to.mSplineTargetType = from.mSplineTargetType;
  to.mTargetThreshold = from.mTargetThreshold;
  to.mMaxSpeed = from.mMaxSpeed;
  to.mPredictionTime = from.mPredictionTime;
  to.mLocalOffset = from.mLocalOffset;
  to.mKeepHeight = from.mKeepHeight;
  to.mAllowInactiveTargets = from.mAllowInactiveTargets;
  to.mPredictTarget = from.mPredictTarget;
  to.mPredictHorizontalOnly = from.mPredictHorizontalOnly;
}

SLdrTargetPositionSplineControl SLdrTargetPositionSplineControl::MakeCopy(const SLdrTargetPositionSplineControl& from) {
  SLdrTargetPositionSplineControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetPositionSplineControl);
