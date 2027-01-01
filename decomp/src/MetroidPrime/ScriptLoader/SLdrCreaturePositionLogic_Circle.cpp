// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_Circle.hpp"

SLdrCreaturePositionLogic_Circle::SLdrCreaturePositionLogic_Circle()
: mMinDistance(5.0f)
, mMaxDistance(15.0f)
, mAnchorMinDistance(4e+01f)
, mAnchorMaxDistance(6e+01f)
, mArrivalDistance(1.0f)
, mFaceTarget(false)
, x39_(false)
, mFlipAtObstacles(false)
, mStopAtWaypoints(false)
, mFlipDirection(false) {}

SLdrCreaturePositionLogic_Circle::~SLdrCreaturePositionLogic_Circle() {}

ETypedefInterfaceType SLdrCreaturePositionLogic_Circle::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xefb3c0b1); }

void SLdrCreaturePositionLogic_Circle::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreaturePositionLogic_Circle::Clone() const {
  rstl::ncrc_ptr< SLdrCreaturePositionLogic_Circle > copy = rstl::make_ncrc_ptr< SLdrCreaturePositionLogic_Circle >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreaturePositionLogic_Circle::Load(SLdrCreaturePositionLogic_Circle& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x795fed1f:
      SLdrCommonPositioningData::Load(to.mCommonPositioningData, in, context);
      break;
    case 0xd27cd5f7:
      SLdrMinMaxDouble::Load(to.mMoveTime, in, context);
      break;
    case 0x2d6188f5:
      SLdrMinMaxDouble::Load(to.mPauseTime, in, context);
      break;
    case 0x98ace151:
      SLdrMinMaxDouble::Load(to.mFlipDirectionTime, in, context);
      break;
    case 0xf18ca052:
      to.mMinDistance = in.ReadReal32();
      break;
    case 0x826e4457:
      to.mMaxDistance = in.ReadReal32();
      break;
    case 0xc42250a0:
      to.mAnchorMinDistance = in.ReadReal32();
      break;
    case 0xa836c9a1:
      to.mAnchorMaxDistance = in.ReadReal32();
      break;
    case 0xf8e362bf:
      to.mArrivalDistance = in.ReadReal32();
      break;
    case 0xcea4cf72:
      to.mFaceTarget = in.ReadBool();
      break;
    case 0x5fd7dd5a:
      to.x39_ = in.ReadBool();
      break;
    case 0x5b658f75:
      to.mFlipAtObstacles = in.ReadBool();
      break;
    case 0x94b290cb:
      to.mStopAtWaypoints = in.ReadBool();
      break;
    case 0xd1d2f075:
      to.mFlipDirection = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreaturePositionLogic_Circle::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x795fed1f:
      size += SLdrCommonPositioningData::CalculateAllocatedMemorySize(in);
      break;
    case 0xd27cd5f7:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    case 0x2d6188f5:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    case 0x98ace151:
      size += SLdrMinMaxDouble::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreaturePositionLogic_Circle::DeepCopyTo(const SLdrCreaturePositionLogic_Circle& from, SLdrCreaturePositionLogic_Circle& to) {
  SLdrCommonPositioningData::DeepCopyTo(from.mCommonPositioningData, to.mCommonPositioningData);
  SLdrMinMaxDouble::DeepCopyTo(from.mMoveTime, to.mMoveTime);
  SLdrMinMaxDouble::DeepCopyTo(from.mPauseTime, to.mPauseTime);
  SLdrMinMaxDouble::DeepCopyTo(from.mFlipDirectionTime, to.mFlipDirectionTime);
  to.mMinDistance = from.mMinDistance;
  to.mMaxDistance = from.mMaxDistance;
  to.mAnchorMinDistance = from.mAnchorMinDistance;
  to.mAnchorMaxDistance = from.mAnchorMaxDistance;
  to.mArrivalDistance = from.mArrivalDistance;
  to.mFaceTarget = from.mFaceTarget;
  to.x39_ = from.x39_;
  to.mFlipAtObstacles = from.mFlipAtObstacles;
  to.mStopAtWaypoints = from.mStopAtWaypoints;
  to.mFlipDirection = from.mFlipDirection;
}

SLdrCreaturePositionLogic_Circle SLdrCreaturePositionLogic_Circle::MakeCopy(const SLdrCreaturePositionLogic_Circle& from) {
  SLdrCreaturePositionLogic_Circle copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreaturePositionLogic_Circle);
