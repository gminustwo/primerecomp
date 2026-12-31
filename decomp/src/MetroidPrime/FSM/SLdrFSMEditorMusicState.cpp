// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorMusicState.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorMusicState::SLdrFSMEditorMusicState()
: SLdrFSMEditorData(0xdbe47550)
, x1c_(0)
, x20_(0) {}

SLdrFSMEditorMusicState::~SLdrFSMEditorMusicState() {}

const SLdrFSMEditorMusicState* SLdrFSMEditorMusicState::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorMusicState* >(properties.Find(0xdbe47550));
}

SLdrFSMEditorMusicState* LoadFSMEditorMusicState(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorMusicState* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorMusicState();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x756a7bd2:
      to->xc_ = CFSMParameterEnum(in);
      break;
    case 0xfdc90d5b:
      to->x14_ = CFSMParameterEnum(in);
      break;
    case 0xdf794e80:
      to->x1c_ = in.ReadUint32();
      break;
    case 0xa7a8ceb7:
      to->x20_ = in.ReadUint32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
