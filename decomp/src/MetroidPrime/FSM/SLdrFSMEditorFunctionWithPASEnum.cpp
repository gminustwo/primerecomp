// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithPASEnum.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFunctionWithPASEnum::SLdrFSMEditorFunctionWithPASEnum()
: SLdrFSMEditorData(0x792e58ee) {}

SLdrFSMEditorFunctionWithPASEnum::~SLdrFSMEditorFunctionWithPASEnum() {}

const SLdrFSMEditorFunctionWithPASEnum* SLdrFSMEditorFunctionWithPASEnum::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFunctionWithPASEnum* >(properties.Find(0x792e58ee));
}

SLdrFSMEditorFunctionWithPASEnum* LoadFSMEditorFunctionWithPASEnum(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFunctionWithPASEnum* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFunctionWithPASEnum();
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
