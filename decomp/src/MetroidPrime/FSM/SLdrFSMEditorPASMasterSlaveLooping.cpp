// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveLooping.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASMasterSlaveLooping::SLdrFSMEditorPASMasterSlaveLooping()
: SLdrFSMEditorData(0xe8064be9)
, mFaceDirection(false)
, x9d_(false)
, mMirroring(1) {}

SLdrFSMEditorPASMasterSlaveLooping::~SLdrFSMEditorPASMasterSlaveLooping() {}

const SLdrFSMEditorPASMasterSlaveLooping* SLdrFSMEditorPASMasterSlaveLooping::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASMasterSlaveLooping* >(properties.Find(0xe8064be9));
}

SLdrFSMEditorPASMasterSlaveLooping* LoadFSMEditorPASMasterSlaveLooping(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASMasterSlaveLooping* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASMasterSlaveLooping();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x15ec4cf9:
      to->mParameters = CFSMParameterData(in);
      break;
    case 0x9a636ee9:
      to->mSlaveParameters = CFSMParameterData(in);
      break;
    case 0x527c1054:
      to->mFaceDirection = in.ReadBool();
      break;
    case 0x8caf7318:
      to->x9d_ = in.ReadBool();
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
