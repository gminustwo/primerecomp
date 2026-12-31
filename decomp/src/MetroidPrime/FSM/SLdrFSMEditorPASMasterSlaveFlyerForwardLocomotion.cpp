// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion::SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion()
: SLdrFSMEditorData(0xed595d68)
, mMinSpeed(0.0625f)
, mMirroring(1)
, mUseAlternatives(false)
, x255_(false) {}

SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion::~SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion() {}

const SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion* SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion* >(properties.Find(0xed595d68));
}

SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion* LoadFSMEditorPASMasterSlaveFlyerForwardLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASMasterSlaveFlyerForwardLocomotion();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe6a787f1:
      to->mIdle = CFSMParameterData(in);
      break;
    case 0xd11dcb04:
      to->mForward = CFSMParameterData(in);
      break;
    case 0x4824eab9:
      to->mAscend = CFSMParameterData(in);
      break;
    case 0x4073216a:
      to->mDescend = CFSMParameterData(in);
      break;
    case 0x10b75e19:
      to->mSlaveIdle = CFSMParameterData(in);
      break;
    case 0x78e278d1:
      to->mSlaveForward = CFSMParameterData(in);
      break;
    case 0x3c4b6cd1:
      to->mSlaveAscend = CFSMParameterData(in);
      break;
    case 0xe98c92bf:
      to->mSlaveDescend = CFSMParameterData(in);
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
      to->x255_ = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
