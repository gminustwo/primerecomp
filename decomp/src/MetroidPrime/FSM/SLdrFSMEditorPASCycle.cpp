// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASCycle.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASCycle::SLdrFSMEditorPASCycle()
: SLdrFSMEditorData(0x10f8de4e)
, mFaceDirection(false)
, xe5_(false)
, mMirroring(1)
, mBreakWhenOver(false) {}

SLdrFSMEditorPASCycle::~SLdrFSMEditorPASCycle() {}

const SLdrFSMEditorPASCycle* SLdrFSMEditorPASCycle::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASCycle* >(properties.Find(0x10f8de4e));
}

SLdrFSMEditorPASCycle* LoadFSMEditorPASCycle(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASCycle* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASCycle();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x874e1095:
      to->mEnter = CFSMParameterData(in);
      break;
    case 0x8eb80168:
      to->mCycle = CFSMParameterData(in);
      break;
    case 0xcbc4d4cf:
      to->mExit = CFSMParameterData(in);
      break;
    case 0x527c1054:
      to->mFaceDirection = in.ReadBool();
      break;
    case 0x8caf7318:
      to->xe5_ = in.ReadBool();
      break;
    case 0x1f086d0a:
      to->mMirroring = in.ReadInt32();
      break;
    case 0x00bd8d35:
      to->mBreakWhenOver = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
