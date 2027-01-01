#pragma once

#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;

// Elements that find out several values at once and leave them in variables of the effect.

// Does it only at first.
class CComplexKeepInitial : public IElement_Sub1 {
public:
  inline explicit CComplexKeepInitial(const CElementTypeComplex& input)
  : IElement_Sub1(NEvaluator::kVT_Complex, NEvaluator::kET_ComplexKeepInitial, input) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, void* out) const override;
  bool IsNodeInitialOnly() const override { return true; }
  bool IsNodeUsingTime() const override { return true; }
  bool RebaseComplexOp(CBuildContext& ctx, IElement* parent) override;
};
CHECK_SIZEOF(CComplexKeepInitial, 0x20);

// The water at a position: its surface above it and its color.
class CComplexWaterProxy : public IElement_Sub3 {
public:
  inline CComplexWaterProxy(const CElementTypeVector& position, const CElementTypeVector& noSurface,
                            const CElementTypeColor& noColor,
                            const NEvaluator::SAddVarAddress& surfaceVar,
                            const NEvaluator::SAddVarAddress& colorVar)
  : IElement_Sub3(NEvaluator::kVT_Complex, NEvaluator::kET_ComplexWaterProxy, position, noSurface,
                  noColor)
  , mSurface(surfaceVar)
  , mColor(colorVar) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, void* out) const override;
  bool IsNodeAddVarRef() const override { return true; }
  void FinalizeRef(CBuildContext& ctx) override;
  int GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs, NEvaluator::EVarContext context,
                CBuildContext& ctx) const override;
  bool RebaseComplexOp(CBuildContext& ctx, IElement* parent) override;

private:
  NEvaluator::SAddVarAddress mSurface;
  NEvaluator::SAddVarAddress mColor;
};
CHECK_SIZEOF(CComplexWaterProxy, 0x38);

// What is below a position.
class CComplexRayCastProxy : public IElement_Sub3 {
public:
  inline CComplexRayCastProxy(const CElementTypeVector& position, const CElementTypeVector& noPoint,
                              const CElementTypeVector& noNormal,
                              const NEvaluator::SAddVarAddress& pointVar,
                              const NEvaluator::SAddVarAddress& normalVar)
  : IElement_Sub3(NEvaluator::kVT_Complex, NEvaluator::kET_ComplexRayCastProxy, position, noPoint,
                  noNormal)
  , mPoint(pointVar)
  , mNormal(normalVar) {}

  static CComplexRayCastProxy* LoadFromStream(CBuildContext& ctx, CInputStream& in);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, void* out) const override;
  bool IsNodeAddVarRef() const override { return true; }
  void FinalizeRef(CBuildContext& ctx) override;
  int GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs, NEvaluator::EVarContext context,
                CBuildContext& ctx) const override;
  bool RebaseComplexOp(CBuildContext& ctx, IElement* parent) override;

private:
  NEvaluator::SAddVarAddress mPoint;
  NEvaluator::SAddVarAddress mNormal;
};
CHECK_SIZEOF(CComplexRayCastProxy, 0x38);
