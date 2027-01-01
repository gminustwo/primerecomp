#include "Kyoto/Particles/CGradientIndexingDescription.hpp"

#include "Kyoto/Particles/CBuildContext.hpp"
#include "rstl/memory_array.hpp"

CColorIndexingDescription::CColorIndexingDescription(const CElementTypeTexture& gradient,
                                                     const CElementTypeTextureTransform& transform,
                                                     int mode,
                                                     const NEvaluator::SAddVarAddress& value)
: CGradientIndexingDescription(NEvaluator::kET_ColorIndexingDescription, gradient, transform, mode,
                               value) {}

COpacityIndexingDescription::COpacityIndexingDescription(
    const CElementTypeTexture& gradient, const CElementTypeTextureTransform& transform, int mode,
    const NEvaluator::SAddVarAddress& value)
: CGradientIndexingDescription(NEvaluator::kET_OpacityIndexingDescription, gradient, transform,
                               mode, value) {}

CGradientIndexingDescription::CGradientIndexingDescription(
    NEvaluator::EType type, const CElementTypeTexture& gradient,
    const CElementTypeTextureTransform& transform, int mode,
    const NEvaluator::SAddVarAddress& value)
: IElement(NEvaluator::kVT_Description, type)
, mGradient(gradient.get())
, mTransform(transform.get())
, mMode(mode)
, mValue(value) {}

CGradientIndexingDescription::~CGradientIndexingDescription() { Clear(); }

void CGradientIndexingDescription::GatherInputs() {
  IElement* const inputs[] = {mGradient, mTransform};
  AddInputs(rstl::memory_array< IElement* const >(inputs, 2));
  IElement::GatherInputs();
}

bool CGradientIndexingDescription::SwapInput(IElement* from, IElement* to) {
  if (mGradient == from) {
    mGradient = to;
    return true;
  }
  if (mTransform == from) {
    mTransform = to;
    return true;
  }
  return false;
}

void CGradientIndexingDescription::Clear() {
  IElement::Clear();
  delete mGradient;
  mGradient = nullptr;
  delete mTransform;
  mTransform = nullptr;
}

void CGradientIndexingDescription::FinalizeRef(CBuildContext& ctx) {
  if (mGradient != nullptr) {
    mGradient->FinalizeRef(ctx);
  }
  if (mTransform != nullptr) {
    mTransform->FinalizeRef(ctx);
  }
  if (mValue.mHasId) {
    mValue = ctx.FinalizeRef(mValue, 0xffff);
  }
}
