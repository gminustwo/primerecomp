// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTargetOrientationSplineControl.hpp"

SLdrTargetOrientationSplineControl::SLdrTargetOrientationSplineControl()
: mTargetOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mSplineTargetType(ELdrSplineTargetType(0))
, mTargetThreshold(0.0f)
, mMaxTurnSpeed(0.0f)
, mPredictionTime(0.0f)
, mLocalOffset(false)
, mKeepLevel(false)
, mAllowInactiveTargets(false)
, mPredictTarget(false)
, mPredictHorizontalOnly(false) {}

SLdrTargetOrientationSplineControl::~SLdrTargetOrientationSplineControl() {}

ETypedefInterfaceType SLdrTargetOrientationSplineControl::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x39c3a3cb); }

void SLdrTargetOrientationSplineControl::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrTargetOrientationSplineControl::Clone() const {
  rstl::ncrc_ptr< SLdrTargetOrientationSplineControl > copy = rstl::make_ncrc_ptr< SLdrTargetOrientationSplineControl >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrTargetOrientationSplineControl::Load(SLdrTargetOrientationSplineControl& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb86ca24d:
      to.mTargetOffset = CVector3f(in);
      break;
    case 0x6f205448:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0xe7d52395:
      SLdrOrientationAxisFlags::Load(to.mOrientationAxisFlags, in, context);
      break;
    case 0x93ed840a:
      to.mSplineTargetType = LdrToEnum_SplineTargetType(in);
      break;
    case 0x3a5e0515:
      to.mTargetThreshold = in.ReadReal32();
      break;
    case 0x0ec0bc2c:
      to.mMaxTurnSpeed = in.ReadReal32();
      break;
    case 0x62d0e5cc:
      to.mPredictionTime = in.ReadReal32();
      break;
    case 0xd0d8fcc9:
      to.mLocalOffset = in.ReadBool();
      break;
    case 0xbd2a15a5:
      to.mKeepLevel = in.ReadBool();
      break;
    case 0x6c314dfe:
      to.mAllowInactiveTargets = in.ReadBool();
      break;
    case 0x96e0fa82:
      to.mPredictTarget = in.ReadBool();
      break;
    case 0xf646a74c:
      to.mPredictHorizontalOnly = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTargetOrientationSplineControl::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6f205448:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0xe7d52395:
      size += SLdrOrientationAxisFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTargetOrientationSplineControl::DeepCopyTo(const SLdrTargetOrientationSplineControl& from, SLdrTargetOrientationSplineControl& to) {
  to.mTargetOffset = from.mTargetOffset;
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  SLdrOrientationAxisFlags::DeepCopyTo(from.mOrientationAxisFlags, to.mOrientationAxisFlags);
  to.mSplineTargetType = from.mSplineTargetType;
  to.mTargetThreshold = from.mTargetThreshold;
  to.mMaxTurnSpeed = from.mMaxTurnSpeed;
  to.mPredictionTime = from.mPredictionTime;
  to.mLocalOffset = from.mLocalOffset;
  to.mKeepLevel = from.mKeepLevel;
  to.mAllowInactiveTargets = from.mAllowInactiveTargets;
  to.mPredictTarget = from.mPredictTarget;
  to.mPredictHorizontalOnly = from.mPredictHorizontalOnly;
}

SLdrTargetOrientationSplineControl SLdrTargetOrientationSplineControl::MakeCopy(const SLdrTargetOrientationSplineControl& from) {
  SLdrTargetOrientationSplineControl copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrTargetOrientationSplineControl);
