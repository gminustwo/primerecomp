// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion::SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion()
: SLdrFSMEditorData(0xfae171f6)
, mMinSpeed(0.05f)
, mMinWalkRate(0.6f)
, mMaxWalkRate(1.4f)
, mMinRunRate(0.0f)
, mMinStateTime(0.2f)
, mMirroring(1) {}

SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion::~SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion() {}

const SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion* SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion* >(properties.Find(0xfae171f6));
}

SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion* LoadFSMEditorPASMasterSlaveHalfCycleLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASMasterSlaveHalfCycleLocomotion();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x70ea5c8b:
      to->mIdleLeft = CFSMParameterData(in);
      break;
    case 0xe9e30d31:
      to->mIdleRight = CFSMParameterData(in);
      break;
    case 0xe5bc35cd:
      to->mWalkLeft = CFSMParameterData(in);
      break;
    case 0x7cb56477:
      to->mWalkRight = CFSMParameterData(in);
      break;
    case 0x81c7fc35:
      to->mRunLeft = CFSMParameterData(in);
      break;
    case 0x18cead8f:
      to->mRunRight = CFSMParameterData(in);
      break;
    case 0x86fa8563:
      to->mSlaveIdleLeft = CFSMParameterData(in);
      break;
    case 0x1ff3d4d9:
      to->mSlaveIdleRight = CFSMParameterData(in);
      break;
    case 0x13acec25:
      to->mSlaveWalkLeft = CFSMParameterData(in);
      break;
    case 0x8aa5bd9f:
      to->mSlaveWalkRight = CFSMParameterData(in);
      break;
    case 0x77d725dd:
      to->mSlaveRunLeft = CFSMParameterData(in);
      break;
    case 0xeede7467:
      to->mSlaveRunRight = CFSMParameterData(in);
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
