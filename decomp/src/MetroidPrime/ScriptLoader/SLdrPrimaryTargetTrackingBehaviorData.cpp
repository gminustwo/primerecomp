// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPrimaryTargetTrackingBehaviorData.hpp"

SLdrPrimaryTargetTrackingBehaviorData::SLdrPrimaryTargetTrackingBehaviorData()
: mStopOnNewTarget(false) {}

SLdrPrimaryTargetTrackingBehaviorData::~SLdrPrimaryTargetTrackingBehaviorData() {}

ETypedefInterfaceType SLdrPrimaryTargetTrackingBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf598b4b0); }

void SLdrPrimaryTargetTrackingBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPrimaryTargetTrackingBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrPrimaryTargetTrackingBehaviorData > copy = rstl::make_ncrc_ptr< SLdrPrimaryTargetTrackingBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPrimaryTargetTrackingBehaviorData::Load(SLdrPrimaryTargetTrackingBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x96cc07a8:
      to.mStopOnNewTarget = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPrimaryTargetTrackingBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPrimaryTargetTrackingBehaviorData::DeepCopyTo(const SLdrPrimaryTargetTrackingBehaviorData& from, SLdrPrimaryTargetTrackingBehaviorData& to) {
  to.mStopOnNewTarget = from.mStopOnNewTarget;
}

SLdrPrimaryTargetTrackingBehaviorData SLdrPrimaryTargetTrackingBehaviorData::MakeCopy(const SLdrPrimaryTargetTrackingBehaviorData& from) {
  SLdrPrimaryTargetTrackingBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPrimaryTargetTrackingBehaviorData);
