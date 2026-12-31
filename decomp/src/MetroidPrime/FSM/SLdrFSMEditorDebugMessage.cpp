// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorDebugMessage.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorDebugMessage::SLdrFSMEditorDebugMessage()
: SLdrFSMEditorData(0xc7a8a28d)
, xc_(true) {}

SLdrFSMEditorDebugMessage::~SLdrFSMEditorDebugMessage() {}

const SLdrFSMEditorDebugMessage* SLdrFSMEditorDebugMessage::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorDebugMessage* >(properties.Find(0xc7a8a28d));
}

SLdrFSMEditorDebugMessage* LoadFSMEditorDebugMessage(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorDebugMessage* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorDebugMessage();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xbe6281fb:
      to->xc_ = in.ReadBool();
      break;
    case 0x234988cf:
      in.SkipAhead(in.ReadInt32());
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
