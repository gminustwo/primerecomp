// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorMasterSlaveLooping.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorMasterSlaveLooping::SLdrFSMEditorMasterSlaveLooping()
: SLdrFSMEditorData(0xdc9fd4e9)
, mAnim(-1)
, mSlaveAnim(-1)
, mFaceDirection(false)
, x15_(false)
, mMirroring(1) {}

SLdrFSMEditorMasterSlaveLooping::~SLdrFSMEditorMasterSlaveLooping() {}

const SLdrFSMEditorMasterSlaveLooping* SLdrFSMEditorMasterSlaveLooping::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorMasterSlaveLooping* >(properties.Find(0xdc9fd4e9));
}

SLdrFSMEditorMasterSlaveLooping* LoadFSMEditorMasterSlaveLooping(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorMasterSlaveLooping* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorMasterSlaveLooping();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x15ec4cf9:
      to->mAnim = in.ReadInt32();
      break;
    case 0x9a636ee9:
      to->mSlaveAnim = in.ReadInt32();
      break;
    case 0x527c1054:
      to->mFaceDirection = in.ReadBool();
      break;
    case 0x8caf7318:
      to->x15_ = in.ReadBool();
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
