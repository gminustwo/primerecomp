// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorUpdateGridXY.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorUpdateGridXY::SLdrFSMEditorUpdateGridXY()
: SLdrFSMEditorData(0x443ae7b8)
, mWeight(1e+02f)
, mVariableX(0)
, mVariableY(0) {}

SLdrFSMEditorUpdateGridXY::~SLdrFSMEditorUpdateGridXY() {}

const SLdrFSMEditorUpdateGridXY* SLdrFSMEditorUpdateGridXY::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorUpdateGridXY* >(properties.Find(0x443ae7b8));
}

SLdrFSMEditorUpdateGridXY* LoadFSMEditorUpdateGridXY(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorUpdateGridXY* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorUpdateGridXY();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x141e8a29:
      to->mParameters = CFSMParameterData(in);
      break;
    case 0xb7c67cd5:
      to->mWeight = in.ReadReal32();
      break;
    case 0x2e6ea256:
      to->mVariableX = in.ReadUint32();
      break;
    case 0x596992c0:
      to->mVariableY = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
