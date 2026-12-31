// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrEffectMP1.hpp"

SLdrEffectMP1::SLdrEffectMP1()
: mPartId(CObjectId::Invalid())
, mElscId(CObjectId::Invalid())
, mRateInverseCamDist(5.0f)
, mRateInverseCamDistRate(0.5f)
, mDuration(0.2f)
, mDurationResetWhileVisible(0.1f)
, mRateCamDistRangeMin(2e+01f)
, mRateCamDistRangeMax(3e+01f)
, mRateCamDistRangeFarRate(0.0f)
, xcc_(0.0f)
, xd0_(0.0f)
, xd4_(1.0f)
, xd8_(1.0f)
, mHotInThermal(false)
, xdd_(false)
, xde_(false)
, mNoTimerUnlessAreaOccluded(false)
, mRebuildSystemsOnActivate(false)
, mUseRateInverseCamDist(false)
, mUseRateCamDistRange(false)
, mCombatVisorVisible(true)
, mThermalVisorVisible(true)
, mXrayVisorVisible(true)
, mDieWhenSystemsDone(false)
, xe7_(false)
, xe8_(false)
, xe9_(false) {}

SLdrEffectMP1::~SLdrEffectMP1() {}

void SLdrEffectMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrEffectMP1::Load(SLdrEffectMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x88fc08e6:
      to.mPartId = CObjectId(in);
      break;
    case 0x6c869d27:
      to.mElscId = CObjectId(in);
      break;
    case 0xe00b9441:
      SLdrLighting_MP1Typedef::Load(to.mLighting, in, context);
      break;
    case 0x3def0de6:
      NScriptLoader::LoadStructures(to.x88_, in, context);
      break;
    case 0xcf6c4262:
      to.mRateInverseCamDist = in.ReadReal32();
      break;
    case 0xed2add6d:
      to.mRateInverseCamDistRate = in.ReadReal32();
      break;
    case 0x4fca7292:
      to.mDuration = in.ReadReal32();
      break;
    case 0xeb2e007b:
      to.mDurationResetWhileVisible = in.ReadReal32();
      break;
    case 0x8dc7fd5e:
      to.mRateCamDistRangeMin = in.ReadReal32();
      break;
    case 0x45375a0b:
      to.mRateCamDistRangeMax = in.ReadReal32();
      break;
    case 0x6d12ca92:
      to.mRateCamDistRangeFarRate = in.ReadReal32();
      break;
    case 0xc655327a:
      to.xcc_ = in.ReadReal32();
      break;
    case 0x0e771e2b:
      to.xd0_ = in.ReadReal32();
      break;
    case 0x682b0402:
      to.xd4_ = in.ReadReal32();
      break;
    case 0xcad36449:
      to.xd8_ = in.ReadReal32();
      break;
    case 0x7f176a6a:
      to.mHotInThermal = in.ReadBool();
      break;
    case 0x0baeccf6:
      to.xdd_ = in.ReadBool();
      break;
    case 0xeba8c46e:
      to.xde_ = in.ReadBool();
      break;
    case 0x85963ef9:
      to.mNoTimerUnlessAreaOccluded = in.ReadBool();
      break;
    case 0xd306c390:
      to.mRebuildSystemsOnActivate = in.ReadBool();
      break;
    case 0x40cff441:
      to.mUseRateInverseCamDist = in.ReadBool();
      break;
    case 0x86e4b31b:
      to.mUseRateCamDistRange = in.ReadBool();
      break;
    case 0x155fa3e4:
      to.mCombatVisorVisible = in.ReadBool();
      break;
    case 0x880e9b91:
      to.mThermalVisorVisible = in.ReadBool();
      break;
    case 0x2ada726b:
      to.mXrayVisorVisible = in.ReadBool();
      break;
    case 0xf13f4e03:
      to.mDieWhenSystemsDone = in.ReadBool();
      break;
    case 0xff985718:
      to.xe7_ = in.ReadBool();
      break;
    case 0x27a57798:
      to.xe8_ = in.ReadBool();
      break;
    case 0x6e74d959:
      to.xe9_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrEffectMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe00b9441:
      size += SLdrLighting_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3def0de6:
      NScriptLoader::AddListSize< SLdrEffectExternalVariableDefaultInfo >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrEffectMP1::DeepCopyTo(const SLdrEffectMP1& from, SLdrEffectMP1& to) {
  to.mPartId = from.mPartId;
  to.mElscId = from.mElscId;
  SLdrLighting_MP1Typedef::DeepCopyTo(from.mLighting, to.mLighting);
  NScriptLoader::DeepCopy(from.x88_, to.x88_);
  to.mRateInverseCamDist = from.mRateInverseCamDist;
  to.mRateInverseCamDistRate = from.mRateInverseCamDistRate;
  to.mDuration = from.mDuration;
  to.mDurationResetWhileVisible = from.mDurationResetWhileVisible;
  to.mRateCamDistRangeMin = from.mRateCamDistRangeMin;
  to.mRateCamDistRangeMax = from.mRateCamDistRangeMax;
  to.mRateCamDistRangeFarRate = from.mRateCamDistRangeFarRate;
  to.xcc_ = from.xcc_;
  to.xd0_ = from.xd0_;
  to.xd4_ = from.xd4_;
  to.xd8_ = from.xd8_;
  to.mHotInThermal = from.mHotInThermal;
  to.xdd_ = from.xdd_;
  to.xde_ = from.xde_;
  to.mNoTimerUnlessAreaOccluded = from.mNoTimerUnlessAreaOccluded;
  to.mRebuildSystemsOnActivate = from.mRebuildSystemsOnActivate;
  to.mUseRateInverseCamDist = from.mUseRateInverseCamDist;
  to.mUseRateCamDistRange = from.mUseRateCamDistRange;
  to.mCombatVisorVisible = from.mCombatVisorVisible;
  to.mThermalVisorVisible = from.mThermalVisorVisible;
  to.mXrayVisorVisible = from.mXrayVisorVisible;
  to.mDieWhenSystemsDone = from.mDieWhenSystemsDone;
  to.xe7_ = from.xe7_;
  to.xe8_ = from.xe8_;
  to.xe9_ = from.xe9_;
}

SLdrEffectMP1 SLdrEffectMP1::MakeCopy(const SLdrEffectMP1& from) {
  SLdrEffectMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrEffectMP1);
