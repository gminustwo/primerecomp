// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorAssignLink.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorAssignLink::SLdrFSMEditorAssignLink()
: SLdrFSMEditorData(0x1cfb845f)
, xc_(0)
, x10_(0) {}

SLdrFSMEditorAssignLink::~SLdrFSMEditorAssignLink() {}

const SLdrFSMEditorAssignLink* SLdrFSMEditorAssignLink::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorAssignLink* >(properties.Find(0x1cfb845f));
}

SLdrFSMEditorAssignLink* LoadFSMEditorAssignLink(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorAssignLink* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorAssignLink();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x148807ba:
      to->xc_ = in.ReadUint32();
      break;
    case 0x7db924a3:
      to->x10_ = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
