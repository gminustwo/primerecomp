// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorOneShot.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorOneShot::SLdrFSMEditorOneShot()
: SLdrFSMEditorData(0x998d4b9f)
, mAnim(-1)
, mFaceDirection(false)
, x11_(false)
, mMirroring(1) {}

SLdrFSMEditorOneShot::~SLdrFSMEditorOneShot() {}

const SLdrFSMEditorOneShot* SLdrFSMEditorOneShot::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorOneShot* >(properties.Find(0x998d4b9f));
}

SLdrFSMEditorOneShot* LoadFSMEditorOneShot(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorOneShot* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorOneShot();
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
