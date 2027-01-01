// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFrameTargetBoundsPositionBehaviorData.hpp"

SLdrFrameTargetBoundsPositionBehaviorData::SLdrFrameTargetBoundsPositionBehaviorData()
: mBoundsBlendTime(CVector3f(0.0f, 0.0f, 0.0f))
, mFrameBottom(0.1f)
, mFrameTop(0.33f)
, mFrameLeft(0.0f)
, mFrameRight(1.0f)
, mCombatFrameBottom(0.1f)
, mCombatFrameTop(0.7f)
, mCombatFrameLeft(0.0f)
, mCombatFrameRight(1.0f)
, mMaxCombatLead(2.5f)
, mCombatLeadRate(1.0f)
, mMinDistance(0.0f)
, mMoveInRate(0.5f)
, mMoveOutRate(1.0f)
, mUseCombatFrame(false)
, mLeadTarget(true)
, mLeadVertically(false)
, mFrameSecondaryTargets(true) {}

SLdrFrameTargetBoundsPositionBehaviorData::~SLdrFrameTargetBoundsPositionBehaviorData() {}

ETypedefInterfaceType SLdrFrameTargetBoundsPositionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9e7e5c83); }

void SLdrFrameTargetBoundsPositionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrFrameTargetBoundsPositionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrFrameTargetBoundsPositionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrFrameTargetBoundsPositionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrFrameTargetBoundsPositionBehaviorData::Load(SLdrFrameTargetBoundsPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbe1c4470:
      to.mLeadSpeedSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x4f40f729:
      to.mLeadAngleSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xc2de76c8:
      to.mLeadTurnSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xf9d3928e:
      SLdrConvergence::Load(to.mLeadConvergence, in, context);
      break;
    case 0x0c788dbe:
      to.mLeadRateSpeedSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x3ca92a1e:
      to.mLeadRateTurnSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x7bf68e14:
      to.mPitchSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xe1913bd9:
      SLdrConvergence::Load(to.mDistanceConvergence, in, context);
      break;
    case 0xe0e17a22:
      SLdrSecondaryTargetFraming::Load(to.mSecondaryTargetFraming, in, context);
      break;
    case 0xe839f8fe:
      to.mBoundsBlendTime = CVector3f(in);
      break;
    case 0xaafed3dc:
      to.mFrameBottom = in.ReadReal32();
      break;
    case 0x8df1f190:
      to.mFrameTop = in.ReadReal32();
      break;
    case 0x7fb914ae:
      to.mFrameLeft = in.ReadReal32();
      break;
    case 0x9fad7bd3:
      to.mFrameRight = in.ReadReal32();
      break;
    case 0x8ec200b1:
      to.mCombatFrameBottom = in.ReadReal32();
      break;
    case 0x730efc97:
      to.mCombatFrameTop = in.ReadReal32();
      break;
    case 0xa1cb0b6c:
      to.mCombatFrameLeft = in.ReadReal32();
      break;
    case 0x9b98f125:
      to.mCombatFrameRight = in.ReadReal32();
      break;
    case 0xe117b984:
      to.mMaxCombatLead = in.ReadReal32();
      break;
    case 0xd9c3126f:
      to.mCombatLeadRate = in.ReadReal32();
      break;
    case 0x70878971:
      to.mMinDistance = in.ReadReal32();
      break;
    case 0x56359355:
      to.mMoveInRate = in.ReadReal32();
      break;
    case 0xc10cf8be:
      to.mMoveOutRate = in.ReadReal32();
      break;
    case 0xa5584260:
      to.mUseCombatFrame = in.ReadBool();
      break;
    case 0x38e17047:
      to.mLeadTarget = in.ReadBool();
      break;
    case 0x67c73664:
      to.mLeadVertically = in.ReadBool();
      break;
    case 0x0d033cfa:
      to.mFrameSecondaryTargets = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFrameTargetBoundsPositionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbe1c4470:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x4f40f729:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xc2de76c8:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xf9d3928e:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0x0c788dbe:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x3ca92a1e:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x7bf68e14:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xe1913bd9:
      size += SLdrConvergence::CalculateAllocatedMemorySize(in);
      break;
    case 0xe0e17a22:
      size += SLdrSecondaryTargetFraming::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFrameTargetBoundsPositionBehaviorData::DeepCopyTo(const SLdrFrameTargetBoundsPositionBehaviorData& from, SLdrFrameTargetBoundsPositionBehaviorData& to) {
  to.mLeadSpeedSpline = from.mLeadSpeedSpline;
  to.mLeadAngleSpline = from.mLeadAngleSpline;
  to.mLeadTurnSpline = from.mLeadTurnSpline;
  SLdrConvergence::DeepCopyTo(from.mLeadConvergence, to.mLeadConvergence);
  to.mLeadRateSpeedSpline = from.mLeadRateSpeedSpline;
  to.mLeadRateTurnSpline = from.mLeadRateTurnSpline;
  to.mPitchSpline = from.mPitchSpline;
  SLdrConvergence::DeepCopyTo(from.mDistanceConvergence, to.mDistanceConvergence);
  SLdrSecondaryTargetFraming::DeepCopyTo(from.mSecondaryTargetFraming, to.mSecondaryTargetFraming);
  to.mBoundsBlendTime = from.mBoundsBlendTime;
  to.mFrameBottom = from.mFrameBottom;
  to.mFrameTop = from.mFrameTop;
  to.mFrameLeft = from.mFrameLeft;
  to.mFrameRight = from.mFrameRight;
  to.mCombatFrameBottom = from.mCombatFrameBottom;
  to.mCombatFrameTop = from.mCombatFrameTop;
  to.mCombatFrameLeft = from.mCombatFrameLeft;
  to.mCombatFrameRight = from.mCombatFrameRight;
  to.mMaxCombatLead = from.mMaxCombatLead;
  to.mCombatLeadRate = from.mCombatLeadRate;
  to.mMinDistance = from.mMinDistance;
  to.mMoveInRate = from.mMoveInRate;
  to.mMoveOutRate = from.mMoveOutRate;
  to.mUseCombatFrame = from.mUseCombatFrame;
  to.mLeadTarget = from.mLeadTarget;
  to.mLeadVertically = from.mLeadVertically;
  to.mFrameSecondaryTargets = from.mFrameSecondaryTargets;
}

SLdrFrameTargetBoundsPositionBehaviorData SLdrFrameTargetBoundsPositionBehaviorData::MakeCopy(const SLdrFrameTargetBoundsPositionBehaviorData& from) {
  SLdrFrameTargetBoundsPositionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrFrameTargetBoundsPositionBehaviorData);
