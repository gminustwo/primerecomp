// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveFlyerForwardLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorMasterSlaveFlyerForwardLocomotion::SLdrFSMEditorMasterSlaveFlyerForwardLocomotion()
: SLdrFSMEditorData(0xdadbbe4e)
, mIdle(-1)
, mForward(-1)
, mAscend(-1)
, mDescend(-1)
, mSlaveIdle(-1)
, mSlaveForward(-1)
, mSlaveAscend(-1)
, mSlaveDescend(-1)
, mMinSpeed(0.0625f)
, mMirroring(1)
, mUseAlternatives(false)
, x35_(false) {}

SLdrFSMEditorMasterSlaveFlyerForwardLocomotion::~SLdrFSMEditorMasterSlaveFlyerForwardLocomotion() {}

const SLdrFSMEditorMasterSlaveFlyerForwardLocomotion* SLdrFSMEditorMasterSlaveFlyerForwardLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorMasterSlaveFlyerForwardLocomotion* >(properties.Find(0xdadbbe4e));
}

SLdrFSMEditorMasterSlaveFlyerForwardLocomotion* LoadFSMEditorMasterSlaveFlyerForwardLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorMasterSlaveFlyerForwardLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorMasterSlaveFlyerForwardLocomotion();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe6a787f1:
      to->mIdle = in.ReadInt32();
      break;
    case 0xd11dcb04:
      to->mForward = in.ReadInt32();
      break;
    case 0x4824eab9:
      to->mAscend = in.ReadInt32();
      break;
    case 0x4073216a:
      to->mDescend = in.ReadInt32();
      break;
    case 0x10b75e19:
      to->mSlaveIdle = in.ReadInt32();
      break;
    case 0x78e278d1:
      to->mSlaveForward = in.ReadInt32();
      break;
    case 0x3c4b6cd1:
      to->mSlaveAscend = in.ReadInt32();
      break;
    case 0xe98c92bf:
      to->mSlaveDescend = in.ReadInt32();
      break;
    case 0x370318a0:
      to->mMinSpeed = in.ReadReal32();
      break;
    case 0x1f086d0a:
      to->mMirroring = in.ReadInt32();
      break;
    case 0x29980a2d:
      to->mUseAlternatives = in.ReadBool();
      break;
    case 0x05f1b058:
      to->x35_ = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
