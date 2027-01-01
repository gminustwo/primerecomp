// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrMovementFacingTriggerLogic.hpp"

SLdrMovementFacingTriggerLogic::SLdrMovementFacingTriggerLogic()
: mAngle(45.0f)
, mMinSpeed(0.0f)
, mMinDistance(0.1f) {}

SLdrMovementFacingTriggerLogic::~SLdrMovementFacingTriggerLogic() {}

ETypedefInterfaceType SLdrMovementFacingTriggerLogic::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xdaf279e5); }

void SLdrMovementFacingTriggerLogic::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrMovementFacingTriggerLogic::Clone() const {
  rstl::ncrc_ptr< SLdrMovementFacingTriggerLogic > copy = rstl::make_ncrc_ptr< SLdrMovementFacingTriggerLogic >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrMovementFacingTriggerLogic::Load(SLdrMovementFacingTriggerLogic& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3024a49c:
      to.mAngle = in.ReadReal32();
      break;
    case 0x0a2abbbd:
      to.mMinSpeed = in.ReadReal32();
      break;
    case 0xcaadf536:
      to.mMinDistance = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrMovementFacingTriggerLogic::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrMovementFacingTriggerLogic::DeepCopyTo(const SLdrMovementFacingTriggerLogic& from, SLdrMovementFacingTriggerLogic& to) {
  to.mAngle = from.mAngle;
  to.mMinSpeed = from.mMinSpeed;
  to.mMinDistance = from.mMinDistance;
}

SLdrMovementFacingTriggerLogic SLdrMovementFacingTriggerLogic::MakeCopy(const SLdrMovementFacingTriggerLogic& from) {
  SLdrMovementFacingTriggerLogic copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrMovementFacingTriggerLogic);
