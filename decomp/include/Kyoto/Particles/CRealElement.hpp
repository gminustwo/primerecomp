#pragma once

#include "Kyoto/Particles/CElementArray.hpp"
#include "Kyoto/Particles/CElementKeyframe.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;

// 0 to 1 between two distances in front of the camera.
class CREDistanceFromCameraBlend : public IElement_Sub2 {
public:
  inline CREDistanceFromCameraBlend(NEvaluator::EType type, const CElementTypeReal& nearDistance,
                                    const CElementTypeReal& farDistance)
  : IElement_Sub2(NEvaluator::kVT_Real, type, nearDistance, farDistance) {}

  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

protected:
  float CalculateBlendValue(const NEvaluator::CVarContext& ctx, int frame,
                            const CVector3f& position) const;
};

class CRESelection : public CElementArray< float > {
public:
  CRESelection(CElementTypeInt& index, int count);
};
CHECK_SIZEOF(CRESelection, 0x30);

class CREKeyframeInput : public CElementKeyframeBase< float > {
public:
  CREKeyframeInput(CBuildContext& ctx, CInputStream& in, bool loop, int count, float loopStart, float start,
      float rate);
  ~CREKeyframeInput() override;

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  void GatherInputs() override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool SwapInput(IElement* from, IElement* to) override;
  NParticle::EKeyframeTimeType GetTimeSpace() const override {
    return NParticle::kKTT_Input;
  }

private:
  SKeyframeInput mCurve;
  IElement* mInput;
};
CHECK_SIZEOF(CREKeyframeInput, 0x48);

class CRERandomSign : public IElement_Sub1 {
public:
  explicit CRERandomSign(CElementTypeReal& a);
  ~CRERandomSign() override;

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CRERandomSign, 0x20);

// Keeps the sign in a variable.
class CREInitialRandomSign : public IElement_Sub1 {
public:
  CREInitialRandomSign(CElementTypeReal& a, const NEvaluator::SAddVarAddress& address,
                       ushort component);
  ~CREInitialRandomSign() override;

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  void FinalizeRef(CBuildContext& ctx) override;
  int GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs, NEvaluator::EVarContext context,
                CBuildContext& ctx) const override;

private:
  NEvaluator::SAddVarAddress mAddress;
  ushort mComponent;
};
CHECK_SIZEOF(CREInitialRandomSign, 0x28);

class CREVisibilityQuery : public IElement {
public:
  CREVisibilityQuery();
  ~CREVisibilityQuery() override;

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CREVisibilityQuery, 0x18);

class CREInverseExposure : public IElement_Sub1 {
public:
  explicit CREInverseExposure(CElementTypeReal& a);
  ~CREInverseExposure() override;

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CREInverseExposure, 0x20);

class CRETicksToSeconds : public IElement_Sub1 {
public:
  explicit CRETicksToSeconds(CElementTypeInt& a);
  ~CRETicksToSeconds() override;

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
};
CHECK_SIZEOF(CRETicksToSeconds, 0x20);

class CREConstant : public IElement {
public:
  inline explicit CREConstant(float value)
  : IElement(NEvaluator::kVT_Real, NEvaluator::kET_REConstant), mValue(value) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeConst() const override { return true; }
  bool IsNodeUsingTime() const override { return false; }

private:
  float mValue;
};
CHECK_SIZEOF(CREConstant, 0x20);

class CREAdd : public IElement_Sub2 {
public:
  inline CREAdd(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_REAdd, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREAdd, 0x28);

class CRESubtract : public IElement_Sub2 {
public:
  inline CRESubtract(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_RESubtract, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CRESubtract, 0x28);

class CREMultiply : public IElement_Sub2 {
public:
  inline CREMultiply(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_REMultiply, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREMultiply, 0x28);

class CREDivide : public IElement_Sub2 {
public:
  inline CREDivide(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_REDivide, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREDivide, 0x28);

class CRENegate : public IElement_Sub1 {
public:
  inline explicit CRENegate(const CElementTypeReal& a)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_RENegate, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CRENegate, 0x20);

class CREReciprocal : public IElement_Sub1 {
public:
  inline explicit CREReciprocal(const CElementTypeReal& a)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REReciprocal, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREReciprocal, 0x20);

class CREAbsoluteValue : public IElement_Sub1 {
public:
  inline explicit CREAbsoluteValue(const CElementTypeReal& a)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REAbsoluteValue, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREAbsoluteValue, 0x20);

class CREMultiplyConstant : public IElement_Sub1 {
public:
  inline CREMultiplyConstant(const CElementTypeReal& a, float factor)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REMultiplyConstant, a), mFactor(factor) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  float mFactor;
};

class CREMultiplyAdd : public IElement_Sub3 {
public:
  inline CREMultiplyAdd(const CElementTypeReal& a, const CElementTypeReal& b,
                        const CElementTypeReal& c)
  : IElement_Sub3(NEvaluator::kVT_Real, NEvaluator::kET_REMultiplyAdd, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREMultiplyAdd, 0x30);

class CREMultiplyAddConstant : public IElement_Sub1 {
public:
  inline CREMultiplyAddConstant(const CElementTypeReal& a, float factor, float add)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REMultiplyAddConstant, a)
  , mFactor(factor)
  , mAdd(add) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  float mFactor;
  float mAdd;
};

class CREBlendConstant : public IElement_Sub1 {
public:
  inline CREBlendConstant(const CElementTypeReal& a, float from, float to)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REBlendConstant, a), mFrom(from), mTo(to) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  float mFrom;
  float mTo;
};

class CREMin : public IElement_Sub2 {
public:
  inline CREMin(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_REMin, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREMin, 0x28);

class CREMax : public IElement_Sub2 {
public:
  inline CREMax(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_REMax, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREMax, 0x28);

class CREClamp : public IElement_Sub3 {
public:
  inline CREClamp(const CElementTypeReal& a, const CElementTypeReal& b, const CElementTypeReal& c)
  : IElement_Sub3(NEvaluator::kVT_Real, NEvaluator::kET_REClamp, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREClamp, 0x30);

class CREClampConstant : public IElement_Sub1 {
public:
  inline CREClampConstant(const CElementTypeReal& a, float min, float max)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REClampConstant, a), mMin(min), mMax(max) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  float mMin;
  float mMax;
};

class CREKeepInitial : public IElement_Sub1 {
public:
  inline explicit CREKeepInitial(const CElementTypeReal& a)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REKeepInitial, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeInitialOnly() const override { return true; }
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CREKeepInitial, 0x20);

class CREInitialSwitch : public IElement_Sub2 {
public:
  inline CREInitialSwitch(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_REInitialSwitch, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CREInitialSwitch, 0x28);

class CRERandom : public IElement_Sub2 {
public:
  inline CRERandom(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_RERandom, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CRERandom, 0x28);

class CRERandomConstant : public IElement {
public:
  inline CRERandomConstant(float min, float range)
  : IElement(NEvaluator::kVT_Real, NEvaluator::kET_RERandomConstant), mMin(min), mRange(range) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  float mMin;
  float mRange;
};

class CREInitialRandom : public IElement_Sub2 {
public:
  inline CREInitialRandom(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_REInitialRandom, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeInitialOnly() const override { return true; }
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CREInitialRandom, 0x28);

class CREInitialRandomConstant : public IElement {
public:
  inline CREInitialRandomConstant(float min, float range)
  : IElement(NEvaluator::kVT_Real, NEvaluator::kET_REInitialRandomConstant)
  , mMin(min)
  , mRange(range) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeInitialOnly() const override { return true; }
  bool IsNodeUsingTime() const override { return true; }

private:
  float mMin;
  float mRange;
};

class CRETimeScale : public IElement_Sub1 {
public:
  inline explicit CRETimeScale(const CElementTypeReal& a)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_RETimeScale, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CRETimeScale, 0x20);

class CREDegreesNormalized : public IElement_Sub1 {
public:
  inline explicit CREDegreesNormalized(const CElementTypeReal& a)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REDegreesNormalized, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CREAdditionalValue : public CElementAddVar {
public:
  inline CREAdditionalValue(const NEvaluator::SAddVarAddress& address, ushort component)
  : CElementAddVar(NEvaluator::kVT_Real, NEvaluator::kET_REAdditionalValue, address, component) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CREAdditionalValue, 0x20);

class CREParentAdditionalValue : public CElementParentAddlVar {
public:
  inline CREParentAdditionalValue(const NEvaluator::SAddVarAddress& address, float fallback)
  : CElementParentAddlVar(NEvaluator::kVT_Real, NEvaluator::kET_REParentAdditionalValue, address)
  , mFallback(fallback) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  float mFallback; // if there is no such variable
};
CHECK_SIZEOF(CREParentAdditionalValue, 0x28);

class CRETopmostAdditionalValue : public CElementParentAddlVar {
public:
  inline CRETopmostAdditionalValue(const NEvaluator::SAddVarAddress& address, float fallback)
  : CElementParentAddlVar(NEvaluator::kVT_Real, NEvaluator::kET_RETopmostAdditionalValue, address)
  , mFallback(fallback) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  float mFallback; // if there is no such variable
};
CHECK_SIZEOF(CRETopmostAdditionalValue, 0x28);

class CRETimeChain : public IElement_Sub3 {
public:
  inline CRETimeChain(const CElementTypeReal& a, const CElementTypeReal& b,
                      const CElementTypeInt& c)
  : IElement_Sub3(NEvaluator::kVT_Real, NEvaluator::kET_RETimeChain, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CRETimeChain, 0x30);

class CREPulse : public IElement_Sub4 {
public:
  inline CREPulse(const CElementTypeInt& a, const CElementTypeInt& b, const CElementTypeReal& c,
                  const CElementTypeReal& d)
  : IElement_Sub4(NEvaluator::kVT_Real, NEvaluator::kET_REClamp, a, b, c, d) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CREPulse, 0x38);

class CRELifetimeTween : public IElement_Sub2 {
public:
  inline CRELifetimeTween(const CElementTypeReal& a, const CElementTypeReal& b,
                          NEvaluator::EVarContextTime context)
  : IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_RELifetimeTween, a, b), mContext(context) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  NEvaluator::EVarContextTime mContext;
};

class CREBlendByLifetimeConstant : public IElement {
public:
  inline CREBlendByLifetimeConstant(NEvaluator::EVarContextTime context, float from, float to)
  : IElement(NEvaluator::kVT_Real, NEvaluator::kET_REBlendByLifetimeConstant)
  , mContext(context)
  , mFrom(from)
  , mTo(to) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  NEvaluator::EVarContextTime mContext;
  float mFrom;
  float mTo;
};

class CREParticleTime : public IElement {
public:
  inline CREParticleTime()
  : IElement(NEvaluator::kVT_Real, NEvaluator::kET_REParticleTime) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};

class CREParticleLifetime : public IElement {
public:
  inline explicit CREParticleLifetime(NEvaluator::EVarContextTime context)
  : IElement(NEvaluator::kVT_Real, NEvaluator::kET_REParticleLifetime), mContext(context) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  NEvaluator::EVarContextTime mContext;
};
CHECK_SIZEOF(CREParticleLifetime, 0x20);

class CREParticleValue_Size_LineLength : public IElement {
public:
  inline CREParticleValue_Size_LineLength()
  : IElement(NEvaluator::kVT_Real, NEvaluator::kET_REParticleValue_Size_LineLength) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CREParticleValue_Size_LineLength, 0x18);

class CREParticleValue_SecondarySize : public IElement {
public:
  inline CREParticleValue_SecondarySize()
  : IElement(NEvaluator::kVT_Real, NEvaluator::kET_REParticleValue_SecondarySize) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CREParticleValue_SecondarySize, 0x18);

class CREParticleValue_Rotation_LineWidth : public IElement {
public:
  inline CREParticleValue_Rotation_LineWidth()
  : IElement(NEvaluator::kVT_Real, NEvaluator::kET_REParticleValue_Rotation_LineWidth) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CREParticleValue_Rotation_LineWidth, 0x18);

class CREConditional : public IElement_Sub3 {
public:
  inline CREConditional(const CElementTypeBool& a, const CElementTypeReal& b,
                        const CElementTypeReal& c)
  : IElement_Sub3(NEvaluator::kVT_Real, NEvaluator::kET_REConditional, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREConditional, 0x30);

class CREConditionalLessThan : public IElement_Sub4 {
public:
  inline CREConditionalLessThan(const CElementTypeReal& a, const CElementTypeReal& b,
                                const CElementTypeReal& c, const CElementTypeReal& d)
  : IElement_Sub4(NEvaluator::kVT_Real, NEvaluator::kET_REConditionalLessThan, a, b, c, d) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREConditionalLessThan, 0x38);

class CREConditionalEquals : public IElement_Sub4 {
public:
  inline CREConditionalEquals(const CElementTypeReal& a, const CElementTypeReal& b,
                              const CElementTypeReal& c, const CElementTypeReal& d)
  : IElement_Sub4(NEvaluator::kVT_Real, NEvaluator::kET_REConditionalEquals, a, b, c, d) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREConditionalEquals, 0x38);

class CREConditionalRange : public IElement_Sub5 {
public:
  inline CREConditionalRange(const CElementTypeReal& a, const CElementTypeReal& b,
                             const CElementTypeReal& c, const CElementTypeReal& d,
                             const CElementTypeReal& e)
  : IElement_Sub5(NEvaluator::kVT_Real, NEvaluator::kET_REConditionalRange, a, b, c, d, e) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREConditionalRange, 0x40);

class CREExternalValue : public IElement_Sub1 {
public:
  inline CREExternalValue(const CElementTypeReal& a, int index)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REExternalValue, a), mIndex(index) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mIndex;
};
CHECK_SIZEOF(CREExternalValue, 0x28);

class MPT_CREExternalValue : public IElement_Sub2 {
public:
  inline MPT_CREExternalValue(const CElementTypeInt& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_MPT_CREExternalValue, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(MPT_CREExternalValue, 0x28);

class CREProxyValue : public IElement_Sub1 {
public:
  inline CREProxyValue(const CElementTypeReal& a, int index)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REProxyValue, a), mIndex(index) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mIndex;
};
CHECK_SIZEOF(CREProxyValue, 0x28);

class CREGlobalValue : public IElement_Sub1 {
public:
  inline CREGlobalValue(const CElementTypeReal& a, int index)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REGlobalValue, a), mIndex(index) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mIndex;
};
CHECK_SIZEOF(CREGlobalValue, 0x28);

class CREIntToReal : public IElement_Sub1 {
public:
  inline explicit CREIntToReal(const CElementTypeInt& a)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REIntToReal, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CREGetTotalCreatedParticleCount : public IElement {
public:
  inline CREGetTotalCreatedParticleCount()
  : IElement(NEvaluator::kVT_Real, NEvaluator::kET_REGetTotalCreatedParticleCount) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};

class CREOscillatingSweep : public IElement_Sub1 {
public:
  inline explicit CREOscillatingSweep(const CElementTypeInt& a)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REOscillatingSweep, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CREOscillatingSweep, 0x20);

class CREPerlinNoise1d : public IElement_Sub1 {
public:
  inline explicit CREPerlinNoise1d(const CElementTypeReal& a)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_REPerlinNoise1d, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CREPerlinNoise2d : public IElement_Sub2 {
public:
  inline CREPerlinNoise2d(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Real, NEvaluator::kET_REPerlinNoise2d, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CREPerlinNoiseOctave1d : public IElement_Sub4 {
public:
  inline CREPerlinNoiseOctave1d(const CElementTypeReal& a, const CElementTypeReal& b,
                                const CElementTypeReal& c, const CElementTypeInt& d)
  : IElement_Sub4(NEvaluator::kVT_Real, NEvaluator::kET_REPerlinNoiseOctave1d, a, b, c, d) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CREPerlinNoiseOctave2d : public IElement_Sub5 {
public:
  inline CREPerlinNoiseOctave2d(const CElementTypeReal& a, const CElementTypeReal& b,
                                const CElementTypeReal& c, const CElementTypeReal& d,
                                const CElementTypeInt& e)
  : IElement_Sub5(NEvaluator::kVT_Real, NEvaluator::kET_REPerlinNoiseOctave2d, a, b, c, d, e) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CRESineWave : public IElement_Sub3 {
public:
  inline CRESineWave(const CElementTypeReal& a, const CElementTypeReal& b,
                     const CElementTypeReal& c)
  : IElement_Sub3(NEvaluator::kVT_Real, NEvaluator::kET_RESineWave, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CRESineWave, 0x30);

class CRECosineWave : public IElement_Sub3 {
public:
  inline CRECosineWave(const CElementTypeReal& a, const CElementTypeReal& b,
                       const CElementTypeReal& c)
  : IElement_Sub3(NEvaluator::kVT_Real, NEvaluator::kET_RECosineWave, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CRECosineWave, 0x30);

// One of the variables the particle got when it was made.
class CEParticleExtraValue : public IElement {
public:
  inline CEParticleExtraValue(NEvaluator::EValueType valueType, NEvaluator::EType type, int place)
  : IElement(valueType, type), mPlace(place) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, SUVElementSet& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeAddVarRef() const override { return true; }

private:
  int mPlace; // in floats
};
CHECK_SIZEOF(CEParticleExtraValue, 0x20);

class CRESolveUsingSystemTime : public IElement_Sub1 {
public:
  inline explicit CRESolveUsingSystemTime(const CElementTypeReal& a)
  : IElement_Sub1(NEvaluator::kVT_Real, NEvaluator::kET_RESolveUsingSystemTime, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CRESolveUsingSystemTime, 0x20);

class CREDistanceFromCameraBlendParticle : public CREDistanceFromCameraBlend {
public:
  inline CREDistanceFromCameraBlendParticle(const CElementTypeReal& nearDistance,
                                            const CElementTypeReal& farDistance)
  : CREDistanceFromCameraBlend(NEvaluator::kET_REDistanceFromCameraBlendParticle, nearDistance,
                               farDistance) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
};
CHECK_SIZEOF(CREDistanceFromCameraBlendParticle, 0x28);

class CREDistanceFromCameraBlendSystem : public CREDistanceFromCameraBlend {
public:
  inline CREDistanceFromCameraBlendSystem(const CElementTypeReal& nearDistance,
                                            const CElementTypeReal& farDistance)
  : CREDistanceFromCameraBlend(NEvaluator::kET_REDistanceFromCameraBlendSystem, nearDistance,
                               farDistance) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return false; }
};
CHECK_SIZEOF(CREDistanceFromCameraBlendSystem, 0x28);

class CREGPUAvailabilty : public IElement {
public:
  inline CREGPUAvailabilty()
  : IElement(NEvaluator::kVT_Real, NEvaluator::kET_REGPUAvailabilty) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return false; }
};
CHECK_SIZEOF(CREGPUAvailabilty, 0x18);

class CREShutdownTimeRemaining : public IElement {
public:
  inline CREShutdownTimeRemaining()
  : IElement(NEvaluator::kVT_Real, NEvaluator::kET_REShutdownTimeRemaining) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREShutdownTimeRemaining, 0x18);

class CREDotProduct : public IElement_Sub2 {
public:
  CREDotProduct(CElementTypeVector& a, CElementTypeVector& b);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREDotProduct, 0x28);

class CREKeyframeEmitter : public CElementKeyframeBase< float > {
public:
  CREKeyframeEmitter(CInputStream& in, bool loop, int end, int start);

  static CREKeyframeEmitter* LoadFromStream(CInputStream& in);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  NParticle::EKeyframeTimeType GetTimeSpace() const override {
    return NParticle::kKTT_Emitter;
  }

private:
  bool mLoop;
  int mEnd;
  int mStart;
};
CHECK_SIZEOF(CREKeyframeEmitter, 0x38);

class CREKeyframeParticle : public CElementKeyframeBase< float > {
public:
  CREKeyframeParticle(NParticle::EKeyframeTimeType timeType, CInputStream& in);

  static CREKeyframeParticle* LoadFromStream(CInputStream& in);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  NParticle::EKeyframeTimeType GetTimeSpace() const override {
    return mTimeType;
  }

private:
  NParticle::EKeyframeTimeType mTimeType; // the particle or a swoosh's nodes
};
CHECK_SIZEOF(CREKeyframeParticle, 0x30);

class CREVectorComponentToReal : public IElement_Sub1 {
public:
  CREVectorComponentToReal(CElementTypeVector& a, int component);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  int mComponent;
};
CHECK_SIZEOF(CREVectorComponentToReal, 0x28);

class CREVectorMagnitude : public IElement_Sub1 {
public:
  explicit CREVectorMagnitude(CElementTypeVector& a);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CREVectorMagnitude, 0x20);

class CREGetColorComponent : public IElement_Sub1 {
public:
  CREGetColorComponent(CElementTypeColor& a, int component);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  int mComponent;
};
CHECK_SIZEOF(CREGetColorComponent, 0x28);

// Counts up to a number, and with "both ways" down again, with pauses at the ends.
class CRETimeOscillatingSweep : public IElement_Sub3 {
public:
  CRETimeOscillatingSweep(bool bothWays, CElementTypeInt& period, CElementTypeInt& startPause,
                          CElementTypeInt& endPause);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  bool mBothWays;
  int mPeriod;
  int mStartPause;
  int mEndPause;
  mutable int mPause; // what is left of it
  mutable int mStep;
  mutable int mLastFrame;
};
CHECK_SIZEOF(CRETimeOscillatingSweep, 0x50);

class CREPerlinNoise3d : public IElement_Sub1 {
public:
  explicit CREPerlinNoise3d(CElementTypeVector& a);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CREPerlinNoise4d : public IElement_Sub2 {
public:
  CREPerlinNoise4d(CElementTypeVector& a, CElementTypeReal& b);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CREPerlinNoiseOctave3d : public IElement_Sub4 {
public:
  CREPerlinNoiseOctave3d(CElementTypeVector& a, CElementTypeReal& b, CElementTypeReal& c,
                         CElementTypeInt& d);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CREPerlinNoiseOctave4d : public IElement_Sub5 {
public:
  CREPerlinNoiseOctave4d(CElementTypeVector& a, CElementTypeReal& b, CElementTypeReal& c,
                         CElementTypeReal& d, CElementTypeInt& e);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool GetConstValue(float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

// A curve over the time since or until a beat of the music.
class CREKeyframeMIDIBeat : public IElement_Sub1 {
public:
  CREKeyframeMIDIBeat(signed char channel, CElementTypeReal& offset, int count, float start,
                      float rate, CInputStream& in);

  static CElementTypeReal LoadFromStream(CBuildContext& ctx, CInputStream& in);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  signed char mChannel;
  int mCount;
  float mStart;
  float mRate;
  float mStep;
  CElementKeyframeBase< float >::TKeys mKeys;
};
CHECK_SIZEOF(CREKeyframeMIDIBeat, 0x48);

class CREKeyframeWholeSwoosh : public CElementKeyframeWholeSwoosh< float > {
public:
  explicit CREKeyframeWholeSwoosh(CInputStream& in);
};
CHECK_SIZEOF(CREKeyframeWholeSwoosh, 0x28);
