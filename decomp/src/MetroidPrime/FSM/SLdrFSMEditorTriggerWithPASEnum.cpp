// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithPASEnum.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorTriggerWithPASEnum::SLdrFSMEditorTriggerWithPASEnum()
: SLdrFSMEditorData(0x7dce9acb) {}

SLdrFSMEditorTriggerWithPASEnum::~SLdrFSMEditorTriggerWithPASEnum() {}

const SLdrFSMEditorTriggerWithPASEnum* SLdrFSMEditorTriggerWithPASEnum::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorTriggerWithPASEnum* >(properties.Find(0x7dce9acb));
}

SLdrFSMEditorTriggerWithPASEnum* LoadFSMEditorTriggerWithPASEnum(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorTriggerWithPASEnum* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorTriggerWithPASEnum();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x234988cf:
      to->mParameter = CFSMParameterEnum(in);
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
