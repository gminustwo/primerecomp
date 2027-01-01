#pragma once

#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "types.h"

// A texture whose colors are places in a gradient.
class CGradientIndexingDescription : public IElement {
public:
  CGradientIndexingDescription(NEvaluator::EType type, const CElementTypeTexture& gradient,
                               const CElementTypeTextureTransform& transform, int mode,
                               const NEvaluator::SAddVarAddress& value);
  ~CGradientIndexingDescription() override;

  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;
  void Clear() override;
  void FinalizeRef(CBuildContext& ctx) override;

  inline const IElement* GetTexture() const { return mGradient; }
  inline const IElement* GetTransform() const { return mTransform; }
  inline int GetMode() const { return mMode; }
  inline const NEvaluator::SAddVarAddress& GetAddress() const { return mValue; }

private:
  IElement* mGradient;
  IElement* mTransform;
  int mMode;
  NEvaluator::SAddVarAddress mValue;
};
CHECK_SIZEOF(CGradientIndexingDescription, 0x30);

class CColorIndexingDescription : public CGradientIndexingDescription {
public:
  CColorIndexingDescription(const CElementTypeTexture& gradient,
                            const CElementTypeTextureTransform& transform, int mode,
                            const NEvaluator::SAddVarAddress& value);
};

class COpacityIndexingDescription : public CGradientIndexingDescription {
public:
  COpacityIndexingDescription(const CElementTypeTexture& gradient,
                              const CElementTypeTextureTransform& transform, int mode,
                              const NEvaluator::SAddVarAddress& value);
};
