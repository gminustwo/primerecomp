// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorAssignEvent.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorAssignEvent::SLdrFSMEditorAssignEvent()
: SLdrFSMEditorData(0xd8e83cd8)
, xc_(0)
, x10_(0) {}

SLdrFSMEditorAssignEvent::~SLdrFSMEditorAssignEvent() {}

const SLdrFSMEditorAssignEvent* SLdrFSMEditorAssignEvent::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorAssignEvent* >(properties.Find(0xd8e83cd8));
}

SLdrFSMEditorAssignEvent* LoadFSMEditorAssignEvent(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorAssignEvent* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorAssignEvent();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x088059ac:
      to->xc_ = in.ReadUint32();
      break;
    case 0x6c82c04f:
      to->x10_ = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
