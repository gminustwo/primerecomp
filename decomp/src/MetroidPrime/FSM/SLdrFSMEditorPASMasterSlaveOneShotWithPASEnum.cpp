// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum::SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum()
: SLdrFSMEditorData(0xe7a54ce2)
, mFaceDirection(false)
, xa5_(false)
, mMirroring(1) {}

SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum::~SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum() {}

const SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum* SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum* >(properties.Find(0xe7a54ce2));
}

SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum* LoadFSMEditorPASMasterSlaveOneShotWithPASEnum(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASMasterSlaveOneShotWithPASEnum();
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
