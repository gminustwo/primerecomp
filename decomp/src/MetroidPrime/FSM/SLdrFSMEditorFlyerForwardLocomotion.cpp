// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorFlyerForwardLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorFlyerForwardLocomotion::SLdrFSMEditorFlyerForwardLocomotion()
: SLdrFSMEditorData(0xe2cd8d8a)
, mIdle(-1)
, mForward(-1)
, mAscend(-1)
, mDescend(-1)
, mMinSpeed(0.0625f)
, mMirroring(1)
, mUseAlternatives(false)
, x25_(false) {}

SLdrFSMEditorFlyerForwardLocomotion::~SLdrFSMEditorFlyerForwardLocomotion() {}

const SLdrFSMEditorFlyerForwardLocomotion* SLdrFSMEditorFlyerForwardLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorFlyerForwardLocomotion* >(properties.Find(0xe2cd8d8a));
}

SLdrFSMEditorFlyerForwardLocomotion* LoadFSMEditorFlyerForwardLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorFlyerForwardLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorFlyerForwardLocomotion();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x16ab5554:
      to->mIdle = in.ReadInt32();
      break;
    case 0xd25c2a94:
      to->mForward = in.ReadInt32();
      break;
    case 0x29ef352d:
      to->mAscend = in.ReadInt32();
      break;
    case 0x4332c0fa:
      to->mDescend = in.ReadInt32();
      break;
    case 0x370318a0:
      to->mMinSpeed = in.ReadReal32();
      break;
    case 0x1f086d0a:
      to->mMirroring = in.ReadInt32();
      break;
    case 0x29980a2d:
      to->mUseAlternatives = in.ReadBool();
      break;
    case 0x05f1b058:
      to->x25_ = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
