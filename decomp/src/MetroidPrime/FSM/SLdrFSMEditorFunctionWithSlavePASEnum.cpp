// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithSlavePASEnum.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFunctionWithSlavePASEnum::SLdrFSMEditorFunctionWithSlavePASEnum()
: SLdrFSMEditorData(0x54a5eddc) {}

SLdrFSMEditorFunctionWithSlavePASEnum::~SLdrFSMEditorFunctionWithSlavePASEnum() {}

const SLdrFSMEditorFunctionWithSlavePASEnum* SLdrFSMEditorFunctionWithSlavePASEnum::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFunctionWithSlavePASEnum* >(properties.Find(0x54a5eddc));
}

SLdrFSMEditorFunctionWithSlavePASEnum* LoadFSMEditorFunctionWithSlavePASEnum(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFunctionWithSlavePASEnum* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFunctionWithSlavePASEnum();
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
