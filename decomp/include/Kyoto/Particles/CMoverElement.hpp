#pragma once

#include "Kyoto/Math/CMotionSpline.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;

// Moves an effect or its emitter. Position, rotation and scale are variables of the effect.
class CMoverElement : public IElement {
public:
  explicit CMoverElement(NEvaluator::EType type);

  bool IsNodeAddVarRef() const override { return true; }

  virtual const NEvaluator::SAddVarAddress& GetPositionAddlVarAddr() const = 0;
  virtual const NEvaluator::SAddVarAddress& GetRotationAddlVarAddr() const = 0;
  virtual const NEvaluator::SAddVarAddress& GetScaleAddlVarAddr() const = 0;
  virtual NEvaluator::SAddVarAddress& PositionAddlVarAddr() = 0;
  virtual NEvaluator::SAddVarAddress& RotationAddlVarAddr() = 0;
  virtual NEvaluator::SAddVarAddress& ScaleAddlVarAddr() = 0;
  virtual bool HasValidRotationAddlVarAddr() const = 0;

  inline const CMoverElement* GetParent() const { return mParent; }
  inline void SetParent(CMoverElement* parent) { mParent = parent; } // guess

protected:
  CMoverElement* mParent; // its own movement comes on top; the name is a guess
};
CHECK_SIZEOF(CMoverElement, 0x20);

// By a speed that modifiers change.
class CSimpleMoverElement : public CMoverElement {
public:
  CSimpleMoverElement(CBuildContext& ctx, CElementTypeVector& position,
                      CElementTypeVector& velocity, CElementTypeRotation& rotation,
                      CElementTypeVector& scale, CElementTypeMoverModifier& modifier,
                      NEvaluator::EVarContext context, ushort component);
  ~CSimpleMoverElement() override;

  static CSimpleMoverElement* LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                             NEvaluator::EVarContext context, ushort component);

  bool UpdateWithContext(const NEvaluator::CVarContext& ctx) const override;
  void GatherInputs() override;
  void FinalizeRef(CBuildContext& ctx) override;
  int GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs, NEvaluator::EVarContext context,
                CBuildContext& ctx) const override;
  const NEvaluator::SAddVarAddress& GetPositionAddlVarAddr() const override { return mPosition; }
  const NEvaluator::SAddVarAddress& GetRotationAddlVarAddr() const override { return mRotation; }
  const NEvaluator::SAddVarAddress& GetScaleAddlVarAddr() const override { return mScale; }
  NEvaluator::SAddVarAddress& PositionAddlVarAddr() override { return mPosition; }
  NEvaluator::SAddVarAddress& RotationAddlVarAddr() override { return mRotation; }
  NEvaluator::SAddVarAddress& ScaleAddlVarAddr() override { return mScale; }
  bool HasValidRotationAddlVarAddr() const override { return mRotation.mHasId; }

private:
  NEvaluator::SAddVarAddress mPosition;
  NEvaluator::SAddVarAddress mVelocity;
  NEvaluator::SAddVarAddress mRotation;
  NEvaluator::SAddVarAddress mScale;
  CMoverModifierElement* mModifier;
  ushort mComponent;
};
CHECK_SIZEOF(CSimpleMoverElement, 0x40);

// Along a path.
class CSplineMoverElement : public CMoverElement {
public:
  enum ELoops : bool { kL_No, kL_Yes }; // the values' names are guesses

  CSplineMoverElement(CBuildContext& ctx, IElement** points, int count, CElementTypeVector& offset,
                      CElementTypeRotation& rotation, CElementTypeVector& scale,
                      CElementTypeInt& duration, int splineType, ELoops loops, float start,
                      NEvaluator::EVarContext context, ushort component);
  ~CSplineMoverElement() override;

  static CSplineMoverElement* LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                             NEvaluator::EVarContext context, ushort component);

  bool UpdateWithContext(const NEvaluator::CVarContext& ctx) const override;
  void GatherInputs() override;
  void FinalizeRef(CBuildContext& ctx) override;
  int GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs, NEvaluator::EVarContext context,
                CBuildContext& ctx) const override;
  const NEvaluator::SAddVarAddress& GetPositionAddlVarAddr() const override { return mPosition; }
  const NEvaluator::SAddVarAddress& GetRotationAddlVarAddr() const override {
    return NEvaluator::SAddVarAddress::Invalid();
  }
  const NEvaluator::SAddVarAddress& GetScaleAddlVarAddr() const override {
    return NEvaluator::SAddVarAddress::Invalid();
  }
  NEvaluator::SAddVarAddress& PositionAddlVarAddr() override { return mPosition; }
  NEvaluator::SAddVarAddress& RotationAddlVarAddr() override {
    return const_cast< NEvaluator::SAddVarAddress& >(NEvaluator::SAddVarAddress::Invalid());
  }
  NEvaluator::SAddVarAddress& ScaleAddlVarAddr() override {
    return const_cast< NEvaluator::SAddVarAddress& >(NEvaluator::SAddVarAddress::Invalid());
  }
  bool HasValidRotationAddlVarAddr() const override { return false; }

private:
  rstl::single_ptr< rstl::vector< NEvaluator::SAddVarAddress > > mPoints;
  NEvaluator::SAddVarAddress mPosition;
  IElement* mOffset;
  IElement* mRotation;
  IElement* mScale;
  IElement* mDuration; // in frames
  int mSplineType;
  bool mLoops;
  float mStart; // how much of the path is behind it at first
  ushort mComponent;
};
CHECK_SIZEOF(CSplineMoverElement, 0x60);
