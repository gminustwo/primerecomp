// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionTerrainMovement.hpp"

SLdrProjectileMotionTerrainMovement::SLdrProjectileMotionTerrainMovement()
: mSpeed(0.0f)
, mEndWithoutGround(false)
, mCrashWithoutGround(false)
, mFollowRotation(true)
, x2f_(false)
, mSnapToGround(false) {}

SLdrProjectileMotionTerrainMovement::~SLdrProjectileMotionTerrainMovement() {}

ETypedefInterfaceType SLdrProjectileMotionTerrainMovement::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x0096a13b); }

void SLdrProjectileMotionTerrainMovement::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrProjectileMotionTerrainMovement::Clone() const {
  rstl::ncrc_ptr< SLdrProjectileMotionTerrainMovement > copy = rstl::make_ncrc_ptr< SLdrProjectileMotionTerrainMovement >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrProjectileMotionTerrainMovement::Load(SLdrProjectileMotionTerrainMovement& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa266f4fd:
      SLdrProjectileMotionCommonData::Load(to.mProjectileMotionCommonData, in, context);
      break;
    case 0xc71a19ea:
      SLdrTerrainAlignmentData::Load(to.mTerrainAlignmentData, in, context);
      break;
    case 0x2d71af6a:
      to.mSpeed = in.ReadReal32();
      break;
    case 0xe3a6e3eb:
      to.mEndWithoutGround = in.ReadBool();
      break;
    case 0xf8ad1108:
      to.mCrashWithoutGround = in.ReadBool();
      break;
    case 0x9fe8f876:
      to.mFollowRotation = in.ReadBool();
      break;
    case 0x44bb6327:
      to.x2f_ = in.ReadBool();
      break;
    case 0x369a2d59:
      to.mSnapToGround = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileMotionTerrainMovement::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa266f4fd:
      size += SLdrProjectileMotionCommonData::CalculateAllocatedMemorySize(in);
      break;
    case 0xc71a19ea:
      size += SLdrTerrainAlignmentData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrProjectileMotionTerrainMovement::DeepCopyTo(const SLdrProjectileMotionTerrainMovement& from, SLdrProjectileMotionTerrainMovement& to) {
  SLdrProjectileMotionCommonData::DeepCopyTo(from.mProjectileMotionCommonData, to.mProjectileMotionCommonData);
  SLdrTerrainAlignmentData::DeepCopyTo(from.mTerrainAlignmentData, to.mTerrainAlignmentData);
  to.mSpeed = from.mSpeed;
  to.mEndWithoutGround = from.mEndWithoutGround;
  to.mCrashWithoutGround = from.mCrashWithoutGround;
  to.mFollowRotation = from.mFollowRotation;
  to.x2f_ = from.x2f_;
  to.mSnapToGround = from.mSnapToGround;
}

SLdrProjectileMotionTerrainMovement SLdrProjectileMotionTerrainMovement::MakeCopy(const SLdrProjectileMotionTerrainMovement& from) {
  SLdrProjectileMotionTerrainMovement copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrProjectileMotionTerrainMovement);
