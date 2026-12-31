#pragma once

#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "types.h"

// Shows only the parts of a particle where a texture is between two values.
class CAnimatedThresholdingDescription : public IElement {
public:
  CAnimatedThresholdingDescription(const CElementTypeTexture& texture,
                                   const CElementTypeTextureTransform& transform, int mode,
                                   const NEvaluator::SAddVarAddress& value1,
                                   const NEvaluator::SAddVarAddress& value2,
                                   const NEvaluator::SAddVarAddress& value3);
  ~CAnimatedThresholdingDescription() override;

  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;
  void Clear() override;
  void FinalizeRef(CBuildContext& ctx) override;

  inline const IElement* GetTexture() const { return mTexture; }
  inline const IElement* GetTransform() const { return mTransform; }
  inline int GetMode() const { return mMode; }
  inline const NEvaluator::SAddVarAddress& GetValue1() const { return mValue1; }
  inline const NEvaluator::SAddVarAddress& GetValue2() const { return mValue2; }
  inline const NEvaluator::SAddVarAddress& GetValue3() const { return mValue3; }

private:
  IElement* mTexture;
  IElement* mTransform;
  int mMode;
  NEvaluator::SAddVarAddress mValue1;
  NEvaluator::SAddVarAddress mValue2;
  NEvaluator::SAddVarAddress mValue3;
};
CHECK_SIZEOF(CAnimatedThresholdingDescription, 0x38);
