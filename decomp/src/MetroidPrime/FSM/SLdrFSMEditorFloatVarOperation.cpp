// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFloatVarOperation.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFloatVarOperation::SLdrFSMEditorFloatVarOperation()
: SLdrFSMEditorData(0xe2f1af13)
, mVariable(0)
, mOperation(0)
, mOtherVariable(0) {}

SLdrFSMEditorFloatVarOperation::~SLdrFSMEditorFloatVarOperation() {}

const SLdrFSMEditorFloatVarOperation* SLdrFSMEditorFloatVarOperation::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFloatVarOperation* >(properties.Find(0xe2f1af13));
}

SLdrFSMEditorFloatVarOperation* LoadFSMEditorFloatVarOperation(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFloatVarOperation* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFloatVarOperation();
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
      to->mOtherVariable = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
