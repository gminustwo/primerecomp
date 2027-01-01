// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPatrolSpeedActionPayload.hpp"

SLdrPatrolSpeedActionPayload::SLdrPatrolSpeedActionPayload()
: mLocomotionAnimation(ELdrLocomotionAnimation(1)) {}

SLdrPatrolSpeedActionPayload::~SLdrPatrolSpeedActionPayload() {}

ETypedefInterfaceType SLdrPatrolSpeedActionPayload::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x517f96ce); }

void SLdrPatrolSpeedActionPayload::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPatrolSpeedActionPayload::Clone() const {
  rstl::ncrc_ptr< SLdrPatrolSpeedActionPayload > copy = rstl::make_ncrc_ptr< SLdrPatrolSpeedActionPayload >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPatrolSpeedActionPayload::Load(SLdrPatrolSpeedActionPayload& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdc878a84:
      to.mLocomotionAnimation = LdrToEnum_LocomotionAnimation(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPatrolSpeedActionPayload::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPatrolSpeedActionPayload::DeepCopyTo(const SLdrPatrolSpeedActionPayload& from, SLdrPatrolSpeedActionPayload& to) {
  to.mLocomotionAnimation = from.mLocomotionAnimation;
}

SLdrPatrolSpeedActionPayload SLdrPatrolSpeedActionPayload::MakeCopy(const SLdrPatrolSpeedActionPayload& from) {
  SLdrPatrolSpeedActionPayload copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPatrolSpeedActionPayload);
