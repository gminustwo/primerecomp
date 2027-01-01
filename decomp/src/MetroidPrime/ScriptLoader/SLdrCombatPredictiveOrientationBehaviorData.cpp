// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCombatPredictiveOrientationBehaviorData.hpp"

SLdrCombatPredictiveOrientationBehaviorData::SLdrCombatPredictiveOrientationBehaviorData()
: x40_(1.0f)
, mMaxOffset(2.5f)
, mMinTargetDistance(0.0f)
, mMaxTargetDistance(15.0f)
, mSigma(0.0f)
, mTargetCount(0) {}

SLdrCombatPredictiveOrientationBehaviorData::~SLdrCombatPredictiveOrientationBehaviorData() {}

ETypedefInterfaceType SLdrCombatPredictiveOrientationBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x993b065d); }

void SLdrCombatPredictiveOrientationBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCombatPredictiveOrientationBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrCombatPredictiveOrientationBehaviorData > copy = rstl::make_ncrc_ptr< SLdrCombatPredictiveOrientationBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCombatPredictiveOrientationBehaviorData::Load(SLdrCombatPredictiveOrientationBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5520c2e6:
      to.mMotionPredictiveData = NScriptLoader::LoadTypedef< SLdrMotionPredictiveOrientationBehaviorData >(in, context);
      break;
    case 0xb37813ae:
      NScriptLoader::LoadValues(to.mTargetTypes, in, context);
      break;
    case 0x8f1429e5:
      to.x40_ = in.ReadReal32();
      break;
    case 0xf92fa0a8:
      to.mMaxOffset = in.ReadReal32();
      break;
    case 0x6a708487:
      to.mMinTargetDistance = in.ReadReal32();
      break;
    case 0x47b436e8:
      to.mMaxTargetDistance = in.ReadReal32();
      break;
    case 0x5d401457:
      to.mSigma = in.ReadReal32();
      break;
    case 0xb01bd780:
      to.mTargetCount = in.ReadInt32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCombatPredictiveOrientationBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5520c2e6:
      size += NScriptLoader::SizeofAllocationsForTypedefInterfaceFromStream(in);
      break;
    case 0xb37813ae:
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

void SLdrCombatPredictiveOrientationBehaviorData::DeepCopyTo(const SLdrCombatPredictiveOrientationBehaviorData& from, SLdrCombatPredictiveOrientationBehaviorData& to) {
  NScriptLoader::DeepCopy(from.mMotionPredictiveData, to.mMotionPredictiveData);
  to.mTargetTypes = from.mTargetTypes;
  to.x40_ = from.x40_;
  to.mMaxOffset = from.mMaxOffset;
  to.mMinTargetDistance = from.mMinTargetDistance;
  to.mMaxTargetDistance = from.mMaxTargetDistance;
  to.mSigma = from.mSigma;
  to.mTargetCount = from.mTargetCount;
}

SLdrCombatPredictiveOrientationBehaviorData SLdrCombatPredictiveOrientationBehaviorData::MakeCopy(const SLdrCombatPredictiveOrientationBehaviorData& from) {
  SLdrCombatPredictiveOrientationBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCombatPredictiveOrientationBehaviorData);
