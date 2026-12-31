// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveOneShot.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASMasterSlaveOneShot::SLdrFSMEditorPASMasterSlaveOneShot()
: SLdrFSMEditorData(0x76e28008)
, mFaceDirection(false)
, x9d_(false)
, mMirroring(1) {}

SLdrFSMEditorPASMasterSlaveOneShot::~SLdrFSMEditorPASMasterSlaveOneShot() {}

const SLdrFSMEditorPASMasterSlaveOneShot* SLdrFSMEditorPASMasterSlaveOneShot::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASMasterSlaveOneShot* >(properties.Find(0x76e28008));
}

SLdrFSMEditorPASMasterSlaveOneShot* LoadFSMEditorPASMasterSlaveOneShot(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASMasterSlaveOneShot* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASMasterSlaveOneShot();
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
