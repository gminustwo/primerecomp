// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraHintTriggerMP1.hpp"

SLdrCameraHintTriggerMP1::SLdrCameraHintTriggerMP1()
: x8_(0.3f)
, mDeactivateOnEntered(false)
, mDeactivateOnExited(false) {}

SLdrCameraHintTriggerMP1::~SLdrCameraHintTriggerMP1() {}

void SLdrCameraHintTriggerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraHintTriggerMP1::Load(SLdrCameraHintTriggerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf163e3d6:
      to.x8_ = in.ReadReal32();
      break;
    case 0x3976ba46:
      to.mDeactivateOnEntered = in.ReadBool();
      break;
    case 0xfd295e65:
      to.mDeactivateOnExited = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraHintTriggerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraHintTriggerMP1::DeepCopyTo(const SLdrCameraHintTriggerMP1& from, SLdrCameraHintTriggerMP1& to) {
  to.x8_ = from.x8_;
  to.mDeactivateOnEntered = from.mDeactivateOnEntered;
  to.mDeactivateOnExited = from.mDeactivateOnExited;
}

SLdrCameraHintTriggerMP1 SLdrCameraHintTriggerMP1::MakeCopy(const SLdrCameraHintTriggerMP1& from) {
  SLdrCameraHintTriggerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraHintTriggerMP1);
