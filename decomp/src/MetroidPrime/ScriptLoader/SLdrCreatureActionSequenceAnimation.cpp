// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreatureActionSequenceAnimation.hpp"

SLdrCreatureActionSequenceAnimation::SLdrCreatureActionSequenceAnimation()
: mActionSequenceAnim(ELdrActionSequenceAnim(5))
, mPlaybackRate(1.0f)
, mDuration(0.0f)
, mLoopCount(0)
, mTargetDistance(1.5f)
, mMinMovementScale(0.5f)
, mMaxMovementScale(2.0f)
, mUseRandomLoopCount(false)
, mAssistDistance(false)
, mPredictTarget(false)
, mStayOnNavMesh(false) {}

SLdrCreatureActionSequenceAnimation::~SLdrCreatureActionSequenceAnimation() {}

void SLdrCreatureActionSequenceAnimation::Load(SLdrCreatureActionSequenceAnimation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x85b6d6cb:
      SLdrMinMaxInteger::Load(to.mMinMaxInteger, in, context);
      break;
    case 0x48cb39f0:
      SLdrPathFindRegionFlags::Load(to.mPathFindRegionFlags, in, context);
      break;
    case 0x155ab6f5:
      to.mActionSequenceAnim = LdrToEnum_ActionSequenceAnim(in);
      break;
    case 0x5296823e:
      to.mPlaybackRate = in.ReadReal32();
      break;
    case 0x0006bfbf:
      to.mDuration = in.ReadReal32();
      break;
    case 0x89ba3c02:
      to.mLoopCount = in.ReadInt32();
      break;
    case 0xde848ba8:
      to.mTargetDistance = in.ReadReal32();
      break;
    case 0x9e389447:
      to.mMinMovementScale = in.ReadReal32();
      break;
    case 0x02c46fee:
      to.mMaxMovementScale = in.ReadReal32();
      break;
    case 0xcd19497e:
      to.mUseRandomLoopCount = in.ReadBool();
      break;
    case 0xc6c1e939:
      to.mAssistDistance = in.ReadBool();
      break;
    case 0xf2a92af7:
      to.mPredictTarget = in.ReadBool();
      break;
    case 0xa650e233:
      to.mStayOnNavMesh = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreatureActionSequenceAnimation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x85b6d6cb:
      size += SLdrMinMaxInteger::CalculateAllocatedMemorySize(in);
      break;
    case 0x48cb39f0:
      size += SLdrPathFindRegionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreatureActionSequenceAnimation::DeepCopyTo(const SLdrCreatureActionSequenceAnimation& from, SLdrCreatureActionSequenceAnimation& to) {
  SLdrMinMaxInteger::DeepCopyTo(from.mMinMaxInteger, to.mMinMaxInteger);
  SLdrPathFindRegionFlags::DeepCopyTo(from.mPathFindRegionFlags, to.mPathFindRegionFlags);
  to.mActionSequenceAnim = from.mActionSequenceAnim;
  to.mPlaybackRate = from.mPlaybackRate;
  to.mDuration = from.mDuration;
  to.mLoopCount = from.mLoopCount;
  to.mTargetDistance = from.mTargetDistance;
  to.mMinMovementScale = from.mMinMovementScale;
  to.mMaxMovementScale = from.mMaxMovementScale;
  to.mUseRandomLoopCount = from.mUseRandomLoopCount;
  to.mAssistDistance = from.mAssistDistance;
  to.mPredictTarget = from.mPredictTarget;
  to.mStayOnNavMesh = from.mStayOnNavMesh;
}

SLdrCreatureActionSequenceAnimation SLdrCreatureActionSequenceAnimation::MakeCopy(const SLdrCreatureActionSequenceAnimation& from) {
  SLdrCreatureActionSequenceAnimation copy;
  DeepCopyTo(from, copy);
  return copy;
}
