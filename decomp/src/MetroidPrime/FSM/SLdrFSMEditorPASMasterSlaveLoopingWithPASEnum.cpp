// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum::SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum()
: SLdrFSMEditorData(0xdc91b3f7)
, mFaceDirection(false)
, xa5_(false)
, mMirroring(1) {}

SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum::~SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum() {}

const SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum* SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum* >(properties.Find(0xdc91b3f7));
}

SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum* LoadFSMEditorPASMasterSlaveLoopingWithPASEnum(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASMasterSlaveLoopingWithPASEnum();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd21f431d:
      to->mParameter = CFSMParameterEnum(in);
      break;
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
      to->xa5_ = in.ReadBool();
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
