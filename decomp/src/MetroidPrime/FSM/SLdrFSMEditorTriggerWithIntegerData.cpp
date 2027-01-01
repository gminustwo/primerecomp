// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithIntegerData.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorTriggerWithIntegerData::SLdrFSMEditorTriggerWithIntegerData()
: SLdrFSMEditorData(0x06754815)
, mValue(0) {}

SLdrFSMEditorTriggerWithIntegerData::~SLdrFSMEditorTriggerWithIntegerData() {}

const SLdrFSMEditorTriggerWithIntegerData* SLdrFSMEditorTriggerWithIntegerData::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorTriggerWithIntegerData* >(properties.Find(0x06754815));
}

SLdrFSMEditorTriggerWithIntegerData* LoadFSMEditorTriggerWithIntegerData(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorTriggerWithIntegerData* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorTriggerWithIntegerData();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x234988cf:
      to->mValue = in.ReadInt32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
