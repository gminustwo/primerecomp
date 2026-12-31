// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMotionPredictiveOrientationBehaviorData.hpp"

SLdrMotionPredictiveOrientationBehaviorData::SLdrMotionPredictiveOrientationBehaviorData()
: mLookAtType(ELdrLookAtType(0))
, mUseMotionDirection(true) {}

SLdrMotionPredictiveOrientationBehaviorData::~SLdrMotionPredictiveOrientationBehaviorData() {}

ETypedefInterfaceType SLdrMotionPredictiveOrientationBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x1e855696); }

void SLdrMotionPredictiveOrientationBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMotionPredictiveOrientationBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrMotionPredictiveOrientationBehaviorData > copy = rstl::make_ncrc_ptr< SLdrMotionPredictiveOrientationBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMotionPredictiveOrientationBehaviorData::Load(SLdrMotionPredictiveOrientationBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd4c70eb5:
      SLdrLookAtOffset::Load(to.mLookAtOffset, in, context);
      break;
    case 0xf1a3da86:
      to.mTurnSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xa1e0d1f0:
      SLdrConvergence::Load(to.mConvergence, in, context);
      break;
    case 0xd2ebf1d9:
      to.mConvergenceSpeedSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x03f13eac:
      to.mLookAtType = LdrToEnum_LookAtType(in);
      break;
    case 0x6659698c:
      to.mUseMotionDirection = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMotionPredictiveOrientationBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd4c70eb5:
      size += SLdrLookAtOffset::CalculateAllocatedMemorySize(in);
      break;
    case 0xf1a3da86:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xa1e0d1f0:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0xd2ebf1d9:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrMotionPredictiveOrientationBehaviorData::DeepCopyTo(const SLdrMotionPredictiveOrientationBehaviorData& from, SLdrMotionPredictiveOrientationBehaviorData& to) {
  SLdrLookAtOffset::DeepCopyTo(from.mLookAtOffset, to.mLookAtOffset);
  to.mTurnSpline = from.mTurnSpline;
  SLdrConvergence::DeepCopyTo(from.mConvergence, to.mConvergence);
  to.mConvergenceSpeedSpline = from.mConvergenceSpeedSpline;
  to.mLookAtType = from.mLookAtType;
  to.mUseMotionDirection = from.mUseMotionDirection;
}

SLdrMotionPredictiveOrientationBehaviorData SLdrMotionPredictiveOrientationBehaviorData::MakeCopy(const SLdrMotionPredictiveOrientationBehaviorData& from) {
  SLdrMotionPredictiveOrientationBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMotionPredictiveOrientationBehaviorData);
