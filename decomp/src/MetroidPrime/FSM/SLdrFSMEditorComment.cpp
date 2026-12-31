// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorComment.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorComment::SLdrFSMEditorComment()
: SLdrFSMEditorData(0xa436940f) {}

SLdrFSMEditorComment::~SLdrFSMEditorComment() {}

const SLdrFSMEditorComment* SLdrFSMEditorComment::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorComment* >(properties.Find(0xa436940f));
}

SLdrFSMEditorComment* LoadFSMEditorComment(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorComment* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorComment();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.ReadBytes(nullptr, bytes);
  }
  return to;
}
