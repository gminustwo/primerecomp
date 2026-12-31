// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASFlyerForwardLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASFlyerForwardLocomotion::SLdrFSMEditorPASFlyerForwardLocomotion()
: SLdrFSMEditorData(0x95b5b7a1)
, mMinSpeed(0.0625f)
, mMirroring(1)
, mUseAlternatives(false)
, x135_(false) {}

SLdrFSMEditorPASFlyerForwardLocomotion::~SLdrFSMEditorPASFlyerForwardLocomotion() {}

const SLdrFSMEditorPASFlyerForwardLocomotion* SLdrFSMEditorPASFlyerForwardLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASFlyerForwardLocomotion* >(properties.Find(0x95b5b7a1));
}

SLdrFSMEditorPASFlyerForwardLocomotion* LoadFSMEditorPASFlyerForwardLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASFlyerForwardLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASFlyerForwardLocomotion();
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x16ab5554:
      to->mIdle = CFSMParameterData(in);
      break;
    case 0xd25c2a94:
      to->mForward = CFSMParameterData(in);
      break;
    case 0x29ef352d:
      to->mAscend = CFSMParameterData(in);
      break;
    case 0x4332c0fa:
      to->mDescend = CFSMParameterData(in);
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
      to->x135_ = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
