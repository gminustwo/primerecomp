// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorLooping.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorLooping::SLdrFSMEditorLooping()
: SLdrFSMEditorData(0x0769807e)
, mAnim(-1)
, mFaceDirection(false)
, x11_(false)
, mMirroring(1) {}

SLdrFSMEditorLooping::~SLdrFSMEditorLooping() {}

const SLdrFSMEditorLooping* SLdrFSMEditorLooping::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorLooping* >(properties.Find(0x0769807e));
}

SLdrFSMEditorLooping* LoadFSMEditorLooping(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorLooping* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorLooping();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf05cf980:
      to->mAnim = in.ReadInt32();
      break;
    case 0x527c1054:
      to->mFaceDirection = in.ReadBool();
      break;
    case 0x8caf7318:
      to->x11_ = in.ReadBool();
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
