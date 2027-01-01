// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorDirectUpdateGridXY.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorDirectUpdateGridXY::SLdrFSMEditorDirectUpdateGridXY()
: SLdrFSMEditorData(0x580c4bdd)
, mAnim(-1)
, mVariableX(0)
, mVariableY(0) {}

SLdrFSMEditorDirectUpdateGridXY::~SLdrFSMEditorDirectUpdateGridXY() {}

const SLdrFSMEditorDirectUpdateGridXY* SLdrFSMEditorDirectUpdateGridXY::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorDirectUpdateGridXY* >(properties.Find(0x580c4bdd));
}

SLdrFSMEditorDirectUpdateGridXY* LoadFSMEditorDirectUpdateGridXY(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorDirectUpdateGridXY* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorDirectUpdateGridXY();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf05cf980:
      to->mAnim = in.ReadInt32();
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
