// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDetectTargetInCombatBehaviorData.hpp"

SLdrDetectTargetInCombatBehaviorData::SLdrDetectTargetInCombatBehaviorData()
: mMinDistance(0.0f)
, mMaxDistance(3e+01f)
, mDelay(0.0f) {}

SLdrDetectTargetInCombatBehaviorData::~SLdrDetectTargetInCombatBehaviorData() {}

ETypedefInterfaceType SLdrDetectTargetInCombatBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x5dc84558); }

void SLdrDetectTargetInCombatBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrDetectTargetInCombatBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrDetectTargetInCombatBehaviorData > copy = rstl::make_ncrc_ptr< SLdrDetectTargetInCombatBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrDetectTargetInCombatBehaviorData::Load(SLdrDetectTargetInCombatBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb0a73428:
      NScriptLoader::LoadValues(to.mScorableTypes, in, context);
      break;
    case 0xa7f9fa94:
      to.mMinDistance = in.ReadReal32();
      break;
    case 0x4f33e476:
      to.mMaxDistance = in.ReadReal32();
      break;
    case 0xb2e04e3d:
      to.mDelay = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDetectTargetInCombatBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb0a73428:
      NScriptLoader::AddValuesSize< CDataEnumValue >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDetectTargetInCombatBehaviorData::DeepCopyTo(const SLdrDetectTargetInCombatBehaviorData& from, SLdrDetectTargetInCombatBehaviorData& to) {
  to.mScorableTypes = from.mScorableTypes;
  to.mMinDistance = from.mMinDistance;
  to.mMaxDistance = from.mMaxDistance;
  to.mDelay = from.mDelay;
}

SLdrDetectTargetInCombatBehaviorData SLdrDetectTargetInCombatBehaviorData::MakeCopy(const SLdrDetectTargetInCombatBehaviorData& from) {
  SLdrDetectTargetInCombatBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrDetectTargetInCombatBehaviorData);
