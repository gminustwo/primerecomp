// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorJump.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorJump::SLdrFSMEditorJump()
: SLdrFSMEditorData(0xf87e56d7)
, mLaunch(-1)
, mArc(-1)
, mLoop(-1)
, mLand(-1)
, mFaceDirectionLaunch(false)
, mFaceDirectionArc(false)
, mFaceDirectionLoop(false)
, mFaceDirectionLand(false)
, mMirroringLaunch(1)
, mMirroringArc(1)
, mMirroringLoop(1)
, mMirroringLand(1) {}

SLdrFSMEditorJump::~SLdrFSMEditorJump() {}

const SLdrFSMEditorJump* SLdrFSMEditorJump::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorJump* >(properties.Find(0xf87e56d7));
}

SLdrFSMEditorJump* LoadFSMEditorJump(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorJump* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorJump();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x81e4ad3c:
      to->mLaunch = in.ReadInt32();
      break;
    case 0x6b7049c5:
      to->mArc = in.ReadInt32();
      break;
    case 0xfe924d2f:
      to->mLoop = in.ReadInt32();
      break;
    case 0xf7cd8519:
      to->mLand = in.ReadInt32();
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
