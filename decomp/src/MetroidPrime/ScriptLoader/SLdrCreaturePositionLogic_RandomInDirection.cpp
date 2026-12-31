// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_RandomInDirection.hpp"

SLdrCreaturePositionLogic_RandomInDirection::SLdrCreaturePositionLogic_RandomInDirection()
: mLineOfSightOffset(CVector3f(0.0f, 2.0f, 0.0f))
, mDirection(CVector3f(0.0f, 0.0f, 1.0f))
, mMinDistance(1e+01f)
, mMaxDistance(2e+01f)
, mMaxTimeWithoutLineOfSight(0.0f)
, mReservedRadius(5.0f)
, mNeedsNavMeshLineOfSight(false)
, mStayInDirection(false)
, mDirectionalLocomotion(false)
, mReservePosition(false) {}

SLdrCreaturePositionLogic_RandomInDirection::~SLdrCreaturePositionLogic_RandomInDirection() {}

ETypedefInterfaceType SLdrCreaturePositionLogic_RandomInDirection::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9a5f8c2d); }

void SLdrCreaturePositionLogic_RandomInDirection::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreaturePositionLogic_RandomInDirection::Clone() const {
  rstl::ncrc_ptr< SLdrCreaturePositionLogic_RandomInDirection > copy = rstl::make_ncrc_ptr< SLdrCreaturePositionLogic_RandomInDirection >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreaturePositionLogic_RandomInDirection::Load(SLdrCreaturePositionLogic_RandomInDirection& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x46f02e0e:
      SLdrCommonPositioningData::Load(to.mCommonPositioningData, in, context);
      break;
    case 0xb4560682:
      to.mLineOfSightOffset = CVector3f(in);
      break;
    case 0xd2be1d6c:
      SLdrLocomotionModeControl::Load(to.mLocomotionModeControl, in, context);
      break;
    case 0xda12e6c6:
      to.mDirection = CVector3f(in);
      break;
    case 0xc51465e0:
      to.mMinDistance = in.ReadReal32();
      break;
    case 0xfd371d34:
      to.mMaxDistance = in.ReadReal32();
      break;
    case 0xed96b5c6:
      to.mMaxTimeWithoutLineOfSight = in.ReadReal32();
      break;
    case 0x9260f43b:
      to.mReservedRadius = in.ReadReal32();
      break;
    case 0x4d7c51f1:
      to.mNeedsNavMeshLineOfSight = in.ReadBool();
      break;
    case 0x1d0e29b1:
      to.mStayInDirection = in.ReadBool();
      break;
    case 0xf20ae6a8:
      to.mDirectionalLocomotion = in.ReadBool();
      break;
    case 0x99154fca:
      to.mReservePosition = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreaturePositionLogic_RandomInDirection::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x46f02e0e:
      size += SLdrCommonPositioningData::CalculateAllocatedMemorySize(in);
      break;
    case 0xd2be1d6c:
      size += SLdrLocomotionModeControl::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreaturePositionLogic_RandomInDirection::DeepCopyTo(const SLdrCreaturePositionLogic_RandomInDirection& from, SLdrCreaturePositionLogic_RandomInDirection& to) {
  SLdrCommonPositioningData::DeepCopyTo(from.mCommonPositioningData, to.mCommonPositioningData);
  to.mLineOfSightOffset = from.mLineOfSightOffset;
  SLdrLocomotionModeControl::DeepCopyTo(from.mLocomotionModeControl, to.mLocomotionModeControl);
  to.mDirection = from.mDirection;
  to.mMinDistance = from.mMinDistance;
  to.mMaxDistance = from.mMaxDistance;
  to.mMaxTimeWithoutLineOfSight = from.mMaxTimeWithoutLineOfSight;
  to.mReservedRadius = from.mReservedRadius;
  to.mNeedsNavMeshLineOfSight = from.mNeedsNavMeshLineOfSight;
  to.mStayInDirection = from.mStayInDirection;
  to.mDirectionalLocomotion = from.mDirectionalLocomotion;
  to.mReservePosition = from.mReservePosition;
}

SLdrCreaturePositionLogic_RandomInDirection SLdrCreaturePositionLogic_RandomInDirection::MakeCopy(const SLdrCreaturePositionLogic_RandomInDirection& from) {
  SLdrCreaturePositionLogic_RandomInDirection copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreaturePositionLogic_RandomInDirection);
