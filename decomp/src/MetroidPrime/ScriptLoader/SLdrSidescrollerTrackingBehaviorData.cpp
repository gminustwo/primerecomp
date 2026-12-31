// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSidescrollerTrackingBehaviorData.hpp"

SLdrSidescrollerTrackingBehaviorData::SLdrSidescrollerTrackingBehaviorData()
: mSidescrollTrackingPriority(ELdrSidescrollTrackingPriority(0))
, mUseSecondaryBounds(false)
, mIgnorePrimaryTargets(false) {}

SLdrSidescrollerTrackingBehaviorData::~SLdrSidescrollerTrackingBehaviorData() {}

ETypedefInterfaceType SLdrSidescrollerTrackingBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x9b395543); }

void SLdrSidescrollerTrackingBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSidescrollerTrackingBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrSidescrollerTrackingBehaviorData > copy = rstl::make_ncrc_ptr< SLdrSidescrollerTrackingBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSidescrollerTrackingBehaviorData::Load(SLdrSidescrollerTrackingBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x70cd7014:
      to.mSidescrollTrackingPriority = LdrToEnum_SidescrollTrackingPriority(in);
      break;
    case 0x0bc97b70:
      to.mUseSecondaryBounds = in.ReadBool();
      break;
    case 0xec619e4f:
      to.mIgnorePrimaryTargets = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSidescrollerTrackingBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSidescrollerTrackingBehaviorData::DeepCopyTo(const SLdrSidescrollerTrackingBehaviorData& from, SLdrSidescrollerTrackingBehaviorData& to) {
  to.mSidescrollTrackingPriority = from.mSidescrollTrackingPriority;
  to.mUseSecondaryBounds = from.mUseSecondaryBounds;
  to.mIgnorePrimaryTargets = from.mIgnorePrimaryTargets;
}

SLdrSidescrollerTrackingBehaviorData SLdrSidescrollerTrackingBehaviorData::MakeCopy(const SLdrSidescrollerTrackingBehaviorData& from) {
  SLdrSidescrollerTrackingBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSidescrollerTrackingBehaviorData);
