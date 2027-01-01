#pragma once

#include "Kyoto/Particles/IElement.hpp"
#include "types.h"

// Stands for an element that isn't there: it never has a value.
class CNullElement : public IElement {
public:
  inline explicit CNullElement(NEvaluator::EValueType valueType)
  : IElement(valueType, NEvaluator::kET_Null) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, bool& out) const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, SUVElementSet& out) const override;
};
CHECK_SIZEOF(CNullElement, 0x18);
