// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorTriggerForLinkedObject.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorTriggerForLinkedObject::SLdrFSMEditorTriggerForLinkedObject()
: SLdrFSMEditorData(0x959cc1ca)
, xc_(0) {}

SLdrFSMEditorTriggerForLinkedObject::~SLdrFSMEditorTriggerForLinkedObject() {}

const SLdrFSMEditorTriggerForLinkedObject* SLdrFSMEditorTriggerForLinkedObject::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorTriggerForLinkedObject* >(properties.Find(0x959cc1ca));
}

SLdrFSMEditorTriggerForLinkedObject* LoadFSMEditorTriggerForLinkedObject(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorTriggerForLinkedObject* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorTriggerForLinkedObject();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x72f389b6:
      to->xc_ = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
