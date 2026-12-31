#include "Kyoto/Particles/CAnimatedThresholdingDescription.hpp"

#include "Kyoto/Particles/CBuildContext.hpp"
#include "rstl/memory_array.hpp"

CAnimatedThresholdingDescription::CAnimatedThresholdingDescription(
    const CElementTypeTexture& texture, const CElementTypeTextureTransform& transform, int mode,
    const NEvaluator::SAddVarAddress& value1, const NEvaluator::SAddVarAddress& value2,
    const NEvaluator::SAddVarAddress& value3)
: IElement(NEvaluator::kVT_Description, NEvaluator::kET_AnimatedThresholdingDescription)
, mTexture(texture.get())
, mTransform(transform.get())
, mMode(mode)
, mValue1(value1)
, mValue2(value2)
, mValue3(value3) {}

CAnimatedThresholdingDescription::~CAnimatedThresholdingDescription() { Clear(); }

void CAnimatedThresholdingDescription::GatherInputs() {
  IElement* const inputs[] = {mTexture, mTransform};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 2));
  IElement::GatherInputs();
}

bool CAnimatedThresholdingDescription::SwapInput(IElement* from, IElement* to) {
  if (mTexture == from) {
    mTexture = to;
    return true;
  }
  if (mTransform == from) {
    mTransform = to;
    return true;
  }
  return false;
}

void CAnimatedThresholdingDescription::Clear() {
  IElement::Clear();
  delete mTexture;
  mTexture = nullptr;
  delete mTransform;
  mTransform = nullptr;
}

void CAnimatedThresholdingDescription::FinalizeRef(CBuildContext& ctx) {
  if (mTexture != nullptr) {
    mTexture->FinalizeRef(ctx);
  }
  if (mTransform != nullptr) {
    mTransform->FinalizeRef(ctx);
  }
  if (mValue1.mHasId) {
    mValue1 = ctx.FinalizeRef(mValue1, 0xffff);
  }
  if (mValue2.mHasId) {
    mValue2 = ctx.FinalizeRef(mValue2, 0xffff);
  }
  if (mValue3.mHasId) {
    mValue3 = ctx.FinalizeRef(mValue3, 0xffff);
  }
}
