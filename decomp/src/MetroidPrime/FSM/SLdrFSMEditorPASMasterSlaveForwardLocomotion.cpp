// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveForwardLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASMasterSlaveForwardLocomotion::SLdrFSMEditorPASMasterSlaveForwardLocomotion()
: SLdrFSMEditorData(0x2494e519)
, mMinSpeed(0.0625f)
, mMirroring(1)
, mUseAlternatives(false)
, mNeverLoop(false) {}

SLdrFSMEditorPASMasterSlaveForwardLocomotion::~SLdrFSMEditorPASMasterSlaveForwardLocomotion() {}

const SLdrFSMEditorPASMasterSlaveForwardLocomotion* SLdrFSMEditorPASMasterSlaveForwardLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASMasterSlaveForwardLocomotion* >(properties.Find(0x2494e519));
}

SLdrFSMEditorPASMasterSlaveForwardLocomotion* LoadFSMEditorPASMasterSlaveForwardLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASMasterSlaveForwardLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASMasterSlaveForwardLocomotion();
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
    case 0x10b75e19:
      to->mSlaveIdle = CFSMParameterData(in);
      break;
    case 0x78e278d1:
      to->mSlaveForward = CFSMParameterData(in);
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
      to->mNeverLoop = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
