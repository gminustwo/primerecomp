// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFunctionForLinkedObject.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFunctionForLinkedObject::SLdrFSMEditorFunctionForLinkedObject()
: SLdrFSMEditorData(0xc948eb1d)
, xc_(0) {}

SLdrFSMEditorFunctionForLinkedObject::~SLdrFSMEditorFunctionForLinkedObject() {}

const SLdrFSMEditorFunctionForLinkedObject* SLdrFSMEditorFunctionForLinkedObject::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFunctionForLinkedObject* >(properties.Find(0xc948eb1d));
}

SLdrFSMEditorFunctionForLinkedObject* LoadFSMEditorFunctionForLinkedObject(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFunctionForLinkedObject* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFunctionForLinkedObject();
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
