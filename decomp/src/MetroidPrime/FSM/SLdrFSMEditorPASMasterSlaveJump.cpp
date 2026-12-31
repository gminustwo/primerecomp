// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveJump.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASMasterSlaveJump::SLdrFSMEditorPASMasterSlaveJump()
: SLdrFSMEditorData(0xa8e78318)
, mFaceDirectionLaunch(false)
, mFaceDirectionArc(false)
, mFaceDirectionLoop(false)
, mFaceDirectionLand(false)
, mMirroringLaunch(1)
, mMirroringArc(1)
, mMirroringLoop(1)
, mMirroringLand(1) {}

SLdrFSMEditorPASMasterSlaveJump::~SLdrFSMEditorPASMasterSlaveJump() {}

const SLdrFSMEditorPASMasterSlaveJump* SLdrFSMEditorPASMasterSlaveJump::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASMasterSlaveJump* >(properties.Find(0xa8e78318));
}

SLdrFSMEditorPASMasterSlaveJump* LoadFSMEditorPASMasterSlaveJump(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASMasterSlaveJump* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASMasterSlaveJump();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x27a8f689:
      to->mLaunch = CFSMParameterData(in);
      break;
    case 0xd0dd429d:
      to->mArc = CFSMParameterData(in);
      break;
    case 0xfdd3acbf:
      to->mLoop = CFSMParameterData(in);
      break;
    case 0xf48c6489:
      to->mLand = CFSMParameterData(in);
      break;
    case 0x898f8c1a:
      to->mSlaveLaunch = CFSMParameterData(in);
      break;
    case 0xb975a719:
      to->mSlaveArc = CFSMParameterData(in);
      break;
    case 0x542c1f6a:
      to->mSlaveLoop = CFSMParameterData(in);
      break;
    case 0x5d73d75c:
      to->mSlaveLand = CFSMParameterData(in);
      break;
    case 0xdb9f8ab8:
      to->mFaceDirectionLaunch = in.ReadBool();
      break;
    case 0x81ff75db:
      to->mFaceDirectionArc = in.ReadBool();
      break;
    case 0xb7710e22:
      to->mFaceDirectionLoop = in.ReadBool();
      break;
    case 0xbe2ec614:
      to->mFaceDirectionLand = in.ReadBool();
      break;
    case 0x28909d3d:
      to->mMirroringLaunch = in.ReadInt32();
      break;
    case 0x08ac1b93:
      to->mMirroringArc = in.ReadInt32();
      break;
    case 0xfbff436d:
      to->mMirroringLoop = in.ReadInt32();
      break;
    case 0xb77d4273:
      to->mMirroringLand = in.ReadInt32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
