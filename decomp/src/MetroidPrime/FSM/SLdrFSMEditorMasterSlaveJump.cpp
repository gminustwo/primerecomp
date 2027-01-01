// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveJump.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorMasterSlaveJump::SLdrFSMEditorMasterSlaveJump()
: SLdrFSMEditorData(0xb770b1eb)
, mLaunch(-1)
, mArc(-1)
, mLoop(-1)
, mLand(-1)
, mSlaveLaunch(-1)
, mSlaveArc(-1)
, mSlaveLoop(-1)
, mSlaveLand(-1)
, mFaceDirectionLaunch(false)
, mFaceDirectionArc(false)
, mFaceDirectionLoop(false)
, mFaceDirectionLand(false)
, mMirroringLaunch(1)
, mMirroringArc(1)
, mMirroringLoop(1)
, mMirroringLand(1) {}

SLdrFSMEditorMasterSlaveJump::~SLdrFSMEditorMasterSlaveJump() {}

const SLdrFSMEditorMasterSlaveJump* SLdrFSMEditorMasterSlaveJump::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorMasterSlaveJump* >(properties.Find(0xb770b1eb));
}

SLdrFSMEditorMasterSlaveJump* LoadFSMEditorMasterSlaveJump(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorMasterSlaveJump* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorMasterSlaveJump();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x27a8f689:
      to->mLaunch = in.ReadInt32();
      break;
    case 0xd0dd429d:
      to->mArc = in.ReadInt32();
      break;
    case 0xfdd3acbf:
      to->mLoop = in.ReadInt32();
      break;
    case 0xf48c6489:
      to->mLand = in.ReadInt32();
      break;
    case 0x898f8c1a:
      to->mSlaveLaunch = in.ReadInt32();
      break;
    case 0xb975a719:
      to->mSlaveArc = in.ReadInt32();
      break;
    case 0x542c1f6a:
      to->mSlaveLoop = in.ReadInt32();
      break;
    case 0x5d73d75c:
      to->mSlaveLand = in.ReadInt32();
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
