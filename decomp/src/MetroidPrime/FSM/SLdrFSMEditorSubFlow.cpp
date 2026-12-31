// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorSubFlow.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorSubFlow::SLdrFSMEditorSubFlow()
: SLdrFSMEditorData(0x1b05cda6)
, mObjectId(gkInvalidAssetId) {}

SLdrFSMEditorSubFlow::~SLdrFSMEditorSubFlow() {}

const SLdrFSMEditorSubFlow* SLdrFSMEditorSubFlow::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorSubFlow* >(properties.Find(0x1b05cda6));
}

SLdrFSMEditorSubFlow* LoadFSMEditorSubFlow(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorSubFlow* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorSubFlow();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xba7d9094:
      to->mObjectId = CObjectId(in);
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
