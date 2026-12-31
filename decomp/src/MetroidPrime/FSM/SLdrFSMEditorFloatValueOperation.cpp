// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFloatValueOperation.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFloatValueOperation::SLdrFSMEditorFloatValueOperation()
: SLdrFSMEditorData(0x4449046f)
, mVariable(0)
, mOperation(0)
, mValue(0.0f) {}

SLdrFSMEditorFloatValueOperation::~SLdrFSMEditorFloatValueOperation() {}

const SLdrFSMEditorFloatValueOperation* SLdrFSMEditorFloatValueOperation::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFloatValueOperation* >(properties.Find(0x4449046f));
}

SLdrFSMEditorFloatValueOperation* LoadFSMEditorFloatValueOperation(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFloatValueOperation* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFloatValueOperation();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb3fc970a:
      to->mVariable = in.ReadUint32();
      break;
    case 0xd12f3a28:
      to->mOperation = in.ReadUint32();
      break;
    case 0xa5441970:
      to->mValue = in.ReadReal32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
