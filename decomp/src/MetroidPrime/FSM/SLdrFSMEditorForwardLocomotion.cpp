// Written by tools/fsm.py. Names and types to correct go in tools/fsm.json.

#include "MetroidPrime/FSM/SLdrFSMEditorForwardLocomotion.hpp"

#include "rstl/new.hpp"

SLdrFSMEditorForwardLocomotion::SLdrFSMEditorForwardLocomotion()
: SLdrFSMEditorData(0xc1528ff5)
, mIdle(-1)
, mForward(-1)
, mMinSpeed(0.0625f)
, mMirroring(1)
, mUseAlternatives(false)
, mNeverLoop(false) {}

SLdrFSMEditorForwardLocomotion::~SLdrFSMEditorForwardLocomotion() {}

const SLdrFSMEditorForwardLocomotion* SLdrFSMEditorForwardLocomotion::GetProperties(const CFSMProperties& properties) {
  return static_cast< const SLdrFSMEditorForwardLocomotion* >(properties.Find(0xc1528ff5));
}

SLdrFSMEditorForwardLocomotion* LoadFSMEditorForwardLocomotion(CInputStream& in, SLdrAllocator& allocator) {
  SLdrFSMEditorForwardLocomotion* to;
  allocator.allocate(to, 1);
  ::new (static_cast< void* >(to)) SLdrFSMEditorForwardLocomotion();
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
