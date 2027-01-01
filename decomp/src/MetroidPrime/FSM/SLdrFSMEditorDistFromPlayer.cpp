// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorDistFromPlayer.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorDistFromPlayer::SLdrFSMEditorDistFromPlayer()
: SLdrFSMEditorData(0x62348167)
, xc_(0)
, x10_(0)
, x14_(true) {}

SLdrFSMEditorDistFromPlayer::~SLdrFSMEditorDistFromPlayer() {}

const SLdrFSMEditorDistFromPlayer* SLdrFSMEditorDistFromPlayer::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorDistFromPlayer* >(properties.Find(0x62348167));
}

SLdrFSMEditorDistFromPlayer* LoadFSMEditorDistFromPlayer(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorDistFromPlayer* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorDistFromPlayer();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3593290f:
      to->xc_ = in.ReadUint32();
      break;
    case 0x72f389b6:
      to->x10_ = in.ReadUint32();
      break;
    case 0x74e1f580:
      to->x14_ = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
