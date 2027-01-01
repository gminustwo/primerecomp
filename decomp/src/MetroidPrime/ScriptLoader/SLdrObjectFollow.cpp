// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrObjectFollow.hpp"

SLdrObjectFollow::SLdrObjectFollow()
: x8_(CVector3f(0.0f, 0.0f, 0.0f))
, x18_(rstl::string_l(""))
, x30_(CVector3f(0.0f, 0.0f, 0.0f))
, mObjectFollowType(ELdrObjectFollowType(0))
, mObjectFollowInitialOffsetSpace(ELdrObjectFollowInitialOffsetSpace(1))
, mObjectFollowRelativeTranslation(ELdrObjectFollowRelativeTranslation(2))
, mObjectFollowOrientation(ELdrObjectFollowOrientation(0))
, mObjectFollowMovementDirectionPlaneConstraint(ELdrObjectFollowMovementDirectionPlaneConstraint(0))
, mObjectFollowRelativeOrientationType(ELdrObjectFollowRelativeOrientationType(0))
, mObjectFollowOrientationAxis(ELdrObjectFollowOrientationAxis(0))
, mObjectFollowApplyOrientation(ELdrObjectFollowApplyOrientation(1))
, x88_(false)
, x89_(true)
, x8a_(false) {}

SLdrObjectFollow::~SLdrObjectFollow() {}

void SLdrObjectFollow::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrObjectFollow::Load(SLdrObjectFollow& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x02571a08:
      to.x8_ = CVector3f(in);
      break;
    case 0x22067d2d:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x6cfa3487:
      to.x30_ = CVector3f(in);
      break;
    case 0x38f4c100:
      NScriptLoader::LoadTypedefs(to.x40_, in, context);
      break;
    case 0x37698a7c:
      to.mObjectFollowType = LdrToEnum_ObjectFollowType(in);
      break;
    case 0x9161614d:
      to.mObjectFollowInitialOffsetSpace = LdrToEnum_ObjectFollowInitialOffsetSpace(in);
      break;
    case 0x879eba87:
      to.mObjectFollowRelativeTranslation = LdrToEnum_ObjectFollowRelativeTranslation(in);
      break;
    case 0x4a8bde83:
      to.mObjectFollowOrientation = LdrToEnum_ObjectFollowOrientation(in);
      break;
    case 0xfb08654e:
      to.mObjectFollowMovementDirectionPlaneConstraint = LdrToEnum_ObjectFollowMovementDirectionPlaneConstraint(in);
      break;
    case 0x0f3ccfce:
      to.mObjectFollowRelativeOrientationType = LdrToEnum_ObjectFollowRelativeOrientationType(in);
      break;
    case 0x026a6f37:
      to.mObjectFollowOrientationAxis = LdrToEnum_ObjectFollowOrientationAxis(in);
      break;
    case 0xd57ce28f:
      to.mObjectFollowApplyOrientation = LdrToEnum_ObjectFollowApplyOrientation(in);
      break;
    case 0x61164606:
      to.x88_ = in.ReadBool();
      break;
    case 0x307b3b05:
      to.x89_ = in.ReadBool();
      break;
    case 0x4a835b32:
      to.x8a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrObjectFollow::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x38f4c100:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrObjectFollow::DeepCopyTo(const SLdrObjectFollow& from, SLdrObjectFollow& to) {
  to.x8_ = from.x8_;
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x30_ = from.x30_;
  NScriptLoader::DeepCopy(from.x40_, to.x40_);
  to.mObjectFollowType = from.mObjectFollowType;
  to.mObjectFollowInitialOffsetSpace = from.mObjectFollowInitialOffsetSpace;
  to.mObjectFollowRelativeTranslation = from.mObjectFollowRelativeTranslation;
  to.mObjectFollowOrientation = from.mObjectFollowOrientation;
  to.mObjectFollowMovementDirectionPlaneConstraint = from.mObjectFollowMovementDirectionPlaneConstraint;
  to.mObjectFollowRelativeOrientationType = from.mObjectFollowRelativeOrientationType;
  to.mObjectFollowOrientationAxis = from.mObjectFollowOrientationAxis;
  to.mObjectFollowApplyOrientation = from.mObjectFollowApplyOrientation;
  to.x88_ = from.x88_;
  to.x89_ = from.x89_;
  to.x8a_ = from.x8a_;
}

SLdrObjectFollow SLdrObjectFollow::MakeCopy(const SLdrObjectFollow& from) {
  SLdrObjectFollow copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrObjectFollow);
