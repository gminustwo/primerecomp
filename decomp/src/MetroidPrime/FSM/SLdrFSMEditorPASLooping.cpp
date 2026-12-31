// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASLooping.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASLooping::SLdrFSMEditorPASLooping()
: SLdrFSMEditorData(0xd2db525f)
, mFaceDirection(false)
, x55_(false)
, mMirroring(1) {}

SLdrFSMEditorPASLooping::~SLdrFSMEditorPASLooping() {}

const SLdrFSMEditorPASLooping* SLdrFSMEditorPASLooping::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASLooping* >(properties.Find(0xd2db525f));
}

SLdrFSMEditorPASLooping* LoadFSMEditorPASLooping(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASLooping* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASLooping();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf05cf980:
      to->mParameters = CFSMParameterData(in);
      break;
    case 0x527c1054:
      to->mFaceDirection = in.ReadBool();
      break;
    case 0x8caf7318:
      to->x55_ = in.ReadBool();
      break;
    case 0x1f086d0a:
      to->mMirroring = in.ReadInt32();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
