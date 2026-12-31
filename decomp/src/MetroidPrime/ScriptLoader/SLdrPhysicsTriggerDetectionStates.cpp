// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPhysicsTriggerDetectionStates.hpp"

SLdrPhysicsTriggerDetectionStates::SLdrPhysicsTriggerDetectionStates()
: mOnGround(false)
, mOffGround(false)
, mLandedThisFrame(false)
, mMoving(false) {}

SLdrPhysicsTriggerDetectionStates::~SLdrPhysicsTriggerDetectionStates() {}

ETypedefInterfaceType SLdrPhysicsTriggerDetectionStates::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xdcdce2d1); }

void SLdrPhysicsTriggerDetectionStates::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPhysicsTriggerDetectionStates::Clone() const {
  rstl::ncrc_ptr< SLdrPhysicsTriggerDetectionStates > copy = rstl::make_ncrc_ptr< SLdrPhysicsTriggerDetectionStates >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPhysicsTriggerDetectionStates::Load(SLdrPhysicsTriggerDetectionStates& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe151f0bc:
      SLdrPhysicsLandedThisFrameData::Load(to.mPhysicsLandedThisFrameData, in, context);
      break;
    case 0x7db97898:
      to.mOnGround = in.ReadBool();
      break;
    case 0x6f88a1a9:
      to.mOffGround = in.ReadBool();
      break;
    case 0x48b0cbbb:
      to.mLandedThisFrame = in.ReadBool();
      break;
    case 0x66f02d8d:
      to.mMoving = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPhysicsTriggerDetectionStates::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe151f0bc:
      size += SLdrPhysicsLandedThisFrameData::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPhysicsTriggerDetectionStates::DeepCopyTo(const SLdrPhysicsTriggerDetectionStates& from, SLdrPhysicsTriggerDetectionStates& to) {
  SLdrPhysicsLandedThisFrameData::DeepCopyTo(from.mPhysicsLandedThisFrameData, to.mPhysicsLandedThisFrameData);
  to.mOnGround = from.mOnGround;
  to.mOffGround = from.mOffGround;
  to.mLandedThisFrame = from.mLandedThisFrame;
  to.mMoving = from.mMoving;
}

SLdrPhysicsTriggerDetectionStates SLdrPhysicsTriggerDetectionStates::MakeCopy(const SLdrPhysicsTriggerDetectionStates& from) {
  SLdrPhysicsTriggerDetectionStates copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPhysicsTriggerDetectionStates);
