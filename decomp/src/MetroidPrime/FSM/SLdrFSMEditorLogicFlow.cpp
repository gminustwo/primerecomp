// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorLogicFlow.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorLogicFlow::SLdrFSMEditorLogicFlow()
: SLdrFSMEditorData(0x44552e63)
, mObjectId(gkInvalidAssetId) {}

SLdrFSMEditorLogicFlow::~SLdrFSMEditorLogicFlow() {}

const SLdrFSMEditorLogicFlow* SLdrFSMEditorLogicFlow::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorLogicFlow* >(properties.Find(0x44552e63));
}

SLdrFSMEditorLogicFlow* LoadFSMEditorLogicFlow(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorLogicFlow* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorLogicFlow();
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
