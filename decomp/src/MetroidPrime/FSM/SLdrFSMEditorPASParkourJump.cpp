// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASParkourJump.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASParkourJump::SLdrFSMEditorPASParkourJump()
: SLdrFSMEditorData(0xb4380d46) {}

SLdrFSMEditorPASParkourJump::~SLdrFSMEditorPASParkourJump() {}

const SLdrFSMEditorPASParkourJump* SLdrFSMEditorPASParkourJump::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASParkourJump* >(properties.Find(0xb4380d46));
}

SLdrFSMEditorPASParkourJump* LoadFSMEditorPASParkourJump(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASParkourJump* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASParkourJump();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x89067ca5:
      to->mGroundLaunch = CFSMParameterData(in);
      break;
    case 0xab64a811:
      to->mGroundToWallArc = CFSMParameterData(in);
      break;
    case 0x703f9294:
      to->mGroundToWallLoop = CFSMParameterData(in);
      break;
    case 0xe27d6d8f:
      to->mWallLand = CFSMParameterData(in);
      break;
    case 0x082eff5a:
      to->mWallLaunch = CFSMParameterData(in);
      break;
    case 0x25c7f75c:
      to->mWallToGroundArc = CFSMParameterData(in);
      break;
    case 0x78dc0ce6:
      to->mWallToGroundLoop = CFSMParameterData(in);
      break;
    case 0x7ee737c5:
      to->mGroundLand = CFSMParameterData(in);
      break;
    case 0x30e7ff0f:
      to->mWallToWallArc = CFSMParameterData(in);
      break;
    case 0x8aab2ca0:
      to->mWallToWallLoop = CFSMParameterData(in);
      break;
    case 0xb86092b1:
      to->mWallToWallInitialLaunch = CFSMParameterData(in);
      break;
    case 0xd616e13a:
      to->mWallToWallRepeatLaunch = CFSMParameterData(in);
      break;
    case 0x83f4e496:
      to->mWallToWallLand = CFSMParameterData(in);
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
