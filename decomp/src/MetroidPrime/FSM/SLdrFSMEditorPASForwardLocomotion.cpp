// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorPASForwardLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorPASForwardLocomotion::SLdrFSMEditorPASForwardLocomotion()
: SLdrFSMEditorData(0x3614739c)
, mMinSpeed(0.0625f)
, mMirroring(1)
, mUseAlternatives(false)
, mNeverLoop(false) {}

SLdrFSMEditorPASForwardLocomotion::~SLdrFSMEditorPASForwardLocomotion() {}

const SLdrFSMEditorPASForwardLocomotion* SLdrFSMEditorPASForwardLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorPASForwardLocomotion* >(properties.Find(0x3614739c));
}

SLdrFSMEditorPASForwardLocomotion* LoadFSMEditorPASForwardLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorPASForwardLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorPASForwardLocomotion();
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
      to->mNeverLoop = in.ReadBool();
      break;
    default:
      in.ReadBytes(nullptr, bytes);
      break;
    }
  }
  return to;
}
