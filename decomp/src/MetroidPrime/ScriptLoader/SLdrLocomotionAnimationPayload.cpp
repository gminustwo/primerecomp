// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLocomotionAnimationPayload.hpp"

SLdrLocomotionAnimationPayload::SLdrLocomotionAnimationPayload()
: mLocomotionAnimation(ELdrLocomotionAnimation(0)) {}

SLdrLocomotionAnimationPayload::~SLdrLocomotionAnimationPayload() {}

ETypedefInterfaceType SLdrLocomotionAnimationPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xefa05071); }

void SLdrLocomotionAnimationPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrLocomotionAnimationPayload::Clone() const {
  rstl::ncrc_ptr< SLdrLocomotionAnimationPayload > copy = rstl::make_ncrc_ptr< SLdrLocomotionAnimationPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrLocomotionAnimationPayload::Load(SLdrLocomotionAnimationPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x90868c53:
      to.mLocomotionAnimation = LdrToEnum_LocomotionAnimation(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLocomotionAnimationPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLocomotionAnimationPayload::DeepCopyTo(const SLdrLocomotionAnimationPayload& from, SLdrLocomotionAnimationPayload& to) {
  to.mLocomotionAnimation = from.mLocomotionAnimation;
}

SLdrLocomotionAnimationPayload SLdrLocomotionAnimationPayload::MakeCopy(const SLdrLocomotionAnimationPayload& from) {
  SLdrLocomotionAnimationPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrLocomotionAnimationPayload);
