// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFloatDataEnumOperation.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFloatDataEnumOperation::SLdrFSMEditorFloatDataEnumOperation()
: SLdrFSMEditorData(0x053fd8a8)
, mVariable(0) {}

SLdrFSMEditorFloatDataEnumOperation::~SLdrFSMEditorFloatDataEnumOperation() {}

const SLdrFSMEditorFloatDataEnumOperation* SLdrFSMEditorFloatDataEnumOperation::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFloatDataEnumOperation* >(properties.Find(0x053fd8a8));
}

SLdrFSMEditorFloatDataEnumOperation* LoadFSMEditorFloatDataEnumOperation(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFloatDataEnumOperation* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFloatDataEnumOperation();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb3fc970a:
      to->mVariable = in.ReadUint32();
      break;
    case 0x0f5cbbfc:
      to->mValue = CDataEnumValue(in);
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
