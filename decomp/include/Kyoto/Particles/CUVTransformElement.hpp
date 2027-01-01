#pragma once

#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CBuildContext;

// Reads several additional variables of the effect.
template < uint N >
class CElementAddtlVars : public IElement {
public:
  inline CElementAddtlVars(NEvaluator::EValueType valueType, NEvaluator::EType type)
  : IElement(valueType, type), mVars(N), mCount(0) {}

  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeAddVarRef() const override { return true; }
  void FinalizeRef(CBuildContext& ctx) override;
  int GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs, NEvaluator::EVarContext context,
                CBuildContext& ctx) const override;

protected:
  rstl::reserved_vector< NEvaluator::SAddVarAddress, N > mVars;
  uchar mCount; // how many of them there are
};

// How a texture is moved, scaled and turned. What isn't as usual becomes a variable of the effect.
class CUVTransformAddtlVarAddr : public CElementAddtlVars< 5 > {
public:
  CUVTransformAddtlVarAddr(CBuildContext& ctx, NEvaluator::EVarContext context,
                           CElementTypeReal& offsetX, CElementTypeReal& offsetY,
                           CElementTypeReal& scaleX, CElementTypeReal& scaleY,
                           CElementTypeReal& rotation);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, SUVTransform& out) const override;

private:
  inline void AddVar(CBuildContext& ctx, NEvaluator::EVarContext context, int which,
                     CElementTypeReal& value);
};
CHECK_SIZEOF(CUVTransformAddtlVarAddr, 0x38);
