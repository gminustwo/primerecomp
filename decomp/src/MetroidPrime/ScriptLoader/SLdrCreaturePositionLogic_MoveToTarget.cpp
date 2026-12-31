// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_MoveToTarget.hpp"

SLdrCreaturePositionLogic_MoveToTarget::SLdrCreaturePositionLogic_MoveToTarget()
: mDistance(5.0f)
, mReservedRadius(5.0f)
, mNeedsNavMeshLineOfSight(false)
, mReservePosition(false)
, mUseLocomotionModeControl(true) {}

SLdrCreaturePositionLogic_MoveToTarget::~SLdrCreaturePositionLogic_MoveToTarget() {}

ETypedefInterfaceType SLdrCreaturePositionLogic_MoveToTarget::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x2eb3cb6c); }

void SLdrCreaturePositionLogic_MoveToTarget::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCreaturePositionLogic_MoveToTarget::Clone() const {
  rstl::ncrc_ptr< SLdrCreaturePositionLogic_MoveToTarget > copy = rstl::make_ncrc_ptr< SLdrCreaturePositionLogic_MoveToTarget >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCreaturePositionLogic_MoveToTarget::Load(SLdrCreaturePositionLogic_MoveToTarget& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd06972c2:
      SLdrCommonPositioningData::Load(to.mCommonPositioningData, in, context);
      break;
    case 0xcf7462cc:
      SLdrLocomotionModeControl::Load(to.mLocomotionModeControl, in, context);
      break;
    case 0x003ac7c8:
      to.mDistance = in.ReadReal32();
      break;
    case 0x23121573:
      to.mReservedRadius = in.ReadReal32();
      break;
    case 0x3a2d62b2:
      to.mNeedsNavMeshLineOfSight = in.ReadBool();
      break;
    case 0xb9d6889b:
      to.mReservePosition = in.ReadBool();
      break;
    case 0x2be3db80:
      to.mUseLocomotionModeControl = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreaturePositionLogic_MoveToTarget::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd06972c2:
      size += SLdrCommonPositioningData::CalculateAllocatedMemorySize(in);
      break;
    case 0xcf7462cc:
      size += SLdrLocomotionModeControl::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrCreaturePositionLogic_MoveToTarget::DeepCopyTo(const SLdrCreaturePositionLogic_MoveToTarget& from, SLdrCreaturePositionLogic_MoveToTarget& to) {
  SLdrCommonPositioningData::DeepCopyTo(from.mCommonPositioningData, to.mCommonPositioningData);
  SLdrLocomotionModeControl::DeepCopyTo(from.mLocomotionModeControl, to.mLocomotionModeControl);
  to.mDistance = from.mDistance;
  to.mReservedRadius = from.mReservedRadius;
  to.mNeedsNavMeshLineOfSight = from.mNeedsNavMeshLineOfSight;
  to.mReservePosition = from.mReservePosition;
  to.mUseLocomotionModeControl = from.mUseLocomotionModeControl;
}

SLdrCreaturePositionLogic_MoveToTarget SLdrCreaturePositionLogic_MoveToTarget::MakeCopy(const SLdrCreaturePositionLogic_MoveToTarget& from) {
  SLdrCreaturePositionLogic_MoveToTarget copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCreaturePositionLogic_MoveToTarget);
