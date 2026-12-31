// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASJump.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASJump::SLdrFSMEditorPASJump()
: SLdrFSMEditorData(0xdc34d3d0)
, mFaceDirectionLaunch(false)
, mFaceDirectionArc(false)
, mFaceDirectionLoop(false)
, mFaceDirectionLand(false)
, mMirroringLaunch(1)
, mMirroringArc(1)
, mMirroringLoop(1)
, mMirroringLand(1) {}

SLdrFSMEditorPASJump::~SLdrFSMEditorPASJump() {}

const SLdrFSMEditorPASJump* SLdrFSMEditorPASJump::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASJump* >(properties.Find(0xdc34d3d0));
}

SLdrFSMEditorPASJump* LoadFSMEditorPASJump(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASJump* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASJump();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x81e4ad3c:
      to->mLaunch = CFSMParameterData(in);
      break;
    case 0x6b7049c5:
      to->mArc = CFSMParameterData(in);
      break;
    case 0xfe924d2f:
      to->mLoop = CFSMParameterData(in);
      break;
    case 0xf7cd8519:
      to->mLand = CFSMParameterData(in);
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
