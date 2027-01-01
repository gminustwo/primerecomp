#include "Kyoto/Particles/CParticleEventOccurrenceData.hpp"

#include "Kyoto/Particles/CBuildContext.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"

CParticleEventOccurrenceData::CParticleEventOccurrenceData()
: mCount(1), mElement(nullptr), mKind(kK_Number) {}

CParticleEventOccurrenceData::CParticleEventOccurrenceData(CBuildContext& ctx, CInputStream& in)
: mCount(1), mElement(nullptr), mKind(kK_Number) {
  Init(ctx, in);
}

CParticleEventOccurrenceData::CParticleEventOccurrenceData(CParticleEventOccurrenceData&& other)
: mCount(0), mElement(nullptr), mKind(other.mKind) {
  switch (other.mKind) {
  case kK_Number:
    mCount = other.mCount;
    break;
  case kK_Element:
    mElement = other.mElement;
    other.mElement = CElementTypeInt(nullptr);
    break;
  case kK_Variable:
    mAddress = other.mAddress;
    other.mAddress.mHasId = false;
    break;
  }
}

CParticleEventOccurrenceData::~CParticleEventOccurrenceData() {
  if (mKind == kK_Element) {
    delete mElement.get();
    mElement = CElementTypeInt(nullptr);
  }
}

void CParticleEventOccurrenceData::Init(CBuildContext& ctx, CInputStream& in) {
  if (CParticleDataFactory::GetClassID(in) == 'NONE') {
    return;
  }

  mElement = CParticleDataFactory::GetIntElement(ctx, in);
  mKind = kK_Element;
  int value = 1;
  if (mElement->IsConstant(nullptr)) {
    if (mElement->GetConstValue(value)) {
      delete mElement.get();
      mElement = CElementTypeInt(nullptr);
      mCount = value;
      mKind = kK_Number;
    }
  } else if (mElement->NeedsStorage(nullptr)) {
    mAddress = ctx.AddDefinedVar(NEvaluator::kVC_System, NEvaluator::kVT_Int,
                                 ctx.mEventCountVars++ + 0xc, mElement.get());
    mKind = kK_Variable;
  }
}

void CParticleEventOccurrenceData::Compile(CBuildContext& ctx) {
  if (mKind == kK_Element) {
    mElement->Compile(ctx, nullptr);
  }
}

void CParticleEventOccurrenceData::FinalizeRef(CBuildContext& ctx) {
  if (mKind == kK_Variable) {
    mAddress = ctx.FinalizeRef(mAddress, 0xffff);
  } else if (mKind == kK_Element) {
    mElement->FinalizeRef(ctx);
  }
}

void CParticleEventOccurrenceData::ClearCompile() {
  if (mKind == kK_Element) {
    mElement->ClearCompile();
  }
}

int CParticleEventOccurrenceData::GetNumInstances(const NEvaluator::CVarContext& ctx) const {
  switch (mKind) {
  case kK_Number:
    return mCount;
  case kK_Element: {
    int count;
    mElement->GetValue(ctx, ctx.mTimes[NEvaluator::kVCT_System].mTime, count);
    return count;
  }
  case kK_Variable:
    return ctx.Var< int >(mAddress);
  default:
    return -1;
  }
}
