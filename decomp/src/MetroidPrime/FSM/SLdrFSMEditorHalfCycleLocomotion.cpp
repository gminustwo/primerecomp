// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorHalfCycleLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorHalfCycleLocomotion::SLdrFSMEditorHalfCycleLocomotion()
: SLdrFSMEditorData(0xa54da096)
, mIdleLeft(-1)
, mIdleRight(-1)
, mWalkLeft(-1)
, mWalkRight(-1)
, mRunLeft(-1)
, mRunRight(-1)
, mMinSpeed(0.05f)
, mMinWalkRate(0.6f)
, mMaxWalkRate(1.4f)
, mMinRunRate(0.0f)
, mMinStateTime(0.2f)
, mMirroring(1) {}

SLdrFSMEditorHalfCycleLocomotion::~SLdrFSMEditorHalfCycleLocomotion() {}

const SLdrFSMEditorHalfCycleLocomotion* SLdrFSMEditorHalfCycleLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorHalfCycleLocomotion* >(properties.Find(0xa54da096));
}

SLdrFSMEditorHalfCycleLocomotion* LoadFSMEditorHalfCycleLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorHalfCycleLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorHalfCycleLocomotion();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x80e68e2e:
      to->mIdleLeft = in.ReadInt32();
      break;
    case 0x19efdf94:
      to->mIdleRight = in.ReadInt32();
      break;
    case 0x15b0e768:
      to->mWalkLeft = in.ReadInt32();
      break;
    case 0x8cb9b6d2:
      to->mWalkRight = in.ReadInt32();
      break;
    case 0x71cb2e90:
      to->mRunLeft = in.ReadInt32();
      break;
    case 0xe8c27f2a:
      to->mRunRight = in.ReadInt32();
      break;
    case 0x370318a0:
      to->mMinSpeed = in.ReadReal32();
      break;
    case 0xb03cebbe:
      to->mMinWalkRate = in.ReadReal32();
      break;
    case 0xe1c550e3:
      to->mMaxWalkRate = in.ReadReal32();
      break;
    case 0xc8601296:
      to->mMinRunRate = in.ReadReal32();
      break;
    case 0xe0092f8a:
      to->mMinStateTime = in.ReadReal32();
      break;
    case 0x1f086d0a:
      to->mMirroring = in.ReadInt32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
