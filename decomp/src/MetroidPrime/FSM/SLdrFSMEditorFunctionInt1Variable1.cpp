// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFunctionInt1Variable1.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFunctionInt1Variable1::SLdrFSMEditorFunctionInt1Variable1()
: SLdrFSMEditorData(0x4ef5714c)
, xc_(0)
, x10_(0) {}

SLdrFSMEditorFunctionInt1Variable1::~SLdrFSMEditorFunctionInt1Variable1() {}

const SLdrFSMEditorFunctionInt1Variable1* SLdrFSMEditorFunctionInt1Variable1::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFunctionInt1Variable1* >(properties.Find(0x4ef5714c));
}

SLdrFSMEditorFunctionInt1Variable1* LoadFSMEditorFunctionInt1Variable1(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFunctionInt1Variable1* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFunctionInt1Variable1();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9dca0ec1:
      to->xc_ = in.ReadUint32();
      break;
    case 0x3593290f:
      to->x10_ = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
