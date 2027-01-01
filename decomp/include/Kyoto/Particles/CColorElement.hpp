#pragma once

#include "Kyoto/Math/CColor4f16.hpp"
#include "Kyoto/Particles/CElementArray.hpp"
#include "Kyoto/Particles/CElementKeyframe.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;

class CCESelection : public CElementArray< CColor4f16 > {
public:
  CCESelection(CElementTypeInt& index, int count);
};
CHECK_SIZEOF(CCESelection, 0x30);

class CCEMultiply : public IElement_Sub2 {
public:
  inline CCEMultiply(const CElementTypeColor& a, const CElementTypeColor& b)
  : IElement_Sub2(NEvaluator::kVT_Color, NEvaluator::kET_CEMultiply, a, b), mOwnsInput1(true), mOwnsInput2(true) {}
  ~CCEMultiply() override;

  inline void SetOwnsInput1(bool owns) { mOwnsInput1 = owns; } // guess

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstValue(CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return false; }

protected:
  inline CCEMultiply(NEvaluator::EType type, const CElementTypeColor& a, const CElementTypeColor& b)
  : IElement_Sub2(NEvaluator::kVT_Color, type, a, b), mOwnsInput1(true), mOwnsInput2(true) {}

  // Inputs that belong to someone else aren't deleted.
  bool mOwnsInput1 : 1;
  bool mOwnsInput2 : 1;
};
CHECK_SIZEOF(CCEMultiply, 0x30);

class CCEConstant : public IElement_Sub4 {
public:
  inline CCEConstant(const CElementTypeReal& a, const CElementTypeReal& b,
                     const CElementTypeReal& c, const CElementTypeReal& d)
  : IElement_Sub4(NEvaluator::kVT_Color, NEvaluator::kET_CEConstant, a, b, c, d) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstValue(CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CCEFastConstant : public IElement {
public:
  inline explicit CCEFastConstant(const CColor4f16& value)
  : IElement(NEvaluator::kVT_Color, NEvaluator::kET_CEFastConstant), mValue(value) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstValue(CColor4f16& out) const override;
  bool IsNodeConst() const override { return true; }
  bool IsNodeUsingTime() const override { return false; }

  inline void SetValue(const CColor4f16& value) { mValue = value; } // guess

private:
  CColor4f16 mValue;
};

class CCEMultiply2x : public CCEMultiply {
public:
  inline CCEMultiply2x(const CElementTypeColor& a, const CElementTypeColor& b)
  : CCEMultiply(NEvaluator::kET_CEMultiply2x, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstValue(CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CCEMultiply2x, 0x30);

class CCEAdditionalValue : public CElementAddVar {
public:
  inline CCEAdditionalValue(const NEvaluator::SAddVarAddress& address, ushort component)
  : CElementAddVar(NEvaluator::kVT_Color, NEvaluator::kET_CEAdditionalValue, address, component) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CCEAdditionalValue, 0x20);

class CCEParentAdditionalValue : public CElementParentAddlVar {
public:
  inline CCEParentAdditionalValue(const NEvaluator::SAddVarAddress& address, const CColor4f16& fallback)
  : CElementParentAddlVar(NEvaluator::kVT_Color, NEvaluator::kET_CEParentAdditionalValue, address)
  , mFallback(fallback) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  CColor4f16 mFallback; // if there is no such variable
};
CHECK_SIZEOF(CCEParentAdditionalValue, 0x28);

class CCETopmostAdditionalValue : public CElementParentAddlVar {
public:
  inline CCETopmostAdditionalValue(const NEvaluator::SAddVarAddress& address, const CColor4f16& fallback)
  : CElementParentAddlVar(NEvaluator::kVT_Color, NEvaluator::kET_CETopmostAdditionalValue, address)
  , mFallback(fallback) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  CColor4f16 mFallback; // if there is no such variable
};
CHECK_SIZEOF(CCETopmostAdditionalValue, 0x28);

class CCEExternalValue : public IElement_Sub1 {
public:
  inline CCEExternalValue(const CElementTypeColor& a, int index)
  : IElement_Sub1(NEvaluator::kVT_Color, NEvaluator::kET_CEExternalValue, a), mIndex(index) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mIndex;
};
CHECK_SIZEOF(CCEExternalValue, 0x28);

class CCEProxyValue : public IElement_Sub1 {
public:
  inline CCEProxyValue(const CElementTypeColor& a, int index)
  : IElement_Sub1(NEvaluator::kVT_Color, NEvaluator::kET_CEProxyValue, a), mIndex(index) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mIndex;
};
CHECK_SIZEOF(CCEProxyValue, 0x28);

class CCEFade : public IElement_Sub3 {
public:
  inline CCEFade(const CElementTypeColor& a, const CElementTypeColor& b, const CElementTypeReal& c)
  : IElement_Sub3(NEvaluator::kVT_Color, NEvaluator::kET_CEFade, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CCEFade, 0x30);

class CCEFadeLifetimeConstant : public IElement {
public:
  inline CCEFadeLifetimeConstant(signed char context, const CColor4f16& from, const CColor4f16& to)
  : IElement(NEvaluator::kVT_Color, NEvaluator::kET_CEFadeLifetimeConstant)
  , mContext(context)
  , mFrom(from)
  , mTo(to) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  signed char mContext;
  CColor4f16 mFrom;
  CColor4f16 mTo; // an EVarContextTime
};
CHECK_SIZEOF(CCEFadeLifetimeConstant, 0x30);

class CCEFadeEnd : public IElement_Sub4 {
public:
  inline CCEFadeEnd(const CElementTypeColor& a, const CElementTypeColor& b,
                    const CElementTypeReal& c, const CElementTypeReal& d)
  : IElement_Sub4(NEvaluator::kVT_Color, NEvaluator::kET_CEFadeEnd, a, b, c, d) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CCEFadeEnd, 0x38);

class CCEKeepInitial : public IElement_Sub1 {
public:
  inline explicit CCEKeepInitial(const CElementTypeColor& a)
  : IElement_Sub1(NEvaluator::kVT_Color, NEvaluator::kET_CEKeepInitial, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool IsNodeInitialOnly() const override { return true; }
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CCEKeepInitial, 0x20);

class CCEInitialSwitch : public IElement_Sub2 {
public:
  inline CCEInitialSwitch(const CElementTypeColor& a, const CElementTypeColor& b)
  : IElement_Sub2(NEvaluator::kVT_Color, NEvaluator::kET_CEInitialSwitch, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CCEInitialSwitch, 0x28);

class CCETimeChain : public IElement_Sub3 {
public:
  inline CCETimeChain(const CElementTypeColor& a, const CElementTypeColor& b,
                      const CElementTypeInt& c)
  : IElement_Sub3(NEvaluator::kVT_Color, NEvaluator::kET_CETimeChain, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CCETimeChain, 0x30);

class CCEPulse : public IElement_Sub4 {
public:
  inline CCEPulse(const CElementTypeInt& a, const CElementTypeInt& b, const CElementTypeColor& c,
                  const CElementTypeColor& d)
  : IElement_Sub4(NEvaluator::kVT_Color, NEvaluator::kET_CEPulse, a, b, c, d) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CCEPulse, 0x38);

class CCEParticleColor : public IElement {
public:
  inline CCEParticleColor()
  : IElement(NEvaluator::kVT_Color, NEvaluator::kET_CEParticleColor) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CCEParticleColor, 0x18);

class CCEVectorAndRealToColor : public IElement_Sub2 {
public:
  inline CCEVectorAndRealToColor(const CElementTypeVector& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Color, NEvaluator::kET_CEVectorAndRealToColor, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstValue(CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CCEVectorAndRealToColor, 0x28);

class CCEModifyAlphaOnly : public IElement_Sub2 {
public:
  inline CCEModifyAlphaOnly(const CElementTypeColor& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Color, NEvaluator::kET_CEModifyAlphaOnly, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstValue(CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CCEModifyAlphaOnly, 0x28);

struct SGradientStop {
  inline explicit SGradientStop(CInputStream& in) : mColor(in), mTime(in.ReadReal32()) {}

  CColor4f16 mColor;
  float mTime; // 0 to 1
};
CHECK_SIZEOF(SGradientStop, 0xc);

class CCEGradient : public IElement_Sub1 {
public:
  inline CCEGradient(const CElementTypeInt& length, rstl::vector< SGradientStop >&& stops,
                     bool loop)
  : IElement_Sub1(NEvaluator::kVT_Color, NEvaluator::kET_CEGradient, length)
  , mStops(rstl::move(stops))
  , mLoop(loop) {}
  ~CCEGradient() override;

  // Only one stop: a constant instead.
  static IElement* LoadFromStreamOptimized(CBuildContext& ctx, CInputStream& in);
  static IElement* LoadFromStream(CBuildContext& ctx, CInputStream& in);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

  void UpdateGradientStops(const rstl::vector< SGradientStop >& stops);

private:
  rstl::vector< SGradientStop > mStops;
  bool mLoop;
};
CHECK_SIZEOF(CCEGradient, 0x38);

class CCEInverseExposure : public IElement_Sub1 {
public:
  inline explicit CCEInverseExposure(const CElementTypeColor& a)
  : IElement_Sub1(NEvaluator::kVT_Color, NEvaluator::kET_CEInverseExposure, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CCEInverseExposure, 0x20);

// A color with three channels from elsewhere.
class CCEConstant1 : public IElement_Sub3 {
public:
  CCEConstant1(const CColor4f16& color, uchar channel1, CElementTypeReal& value1, uchar channel2,
               CElementTypeReal& value2, uchar channel3, CElementTypeReal& value3);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstValue(CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  CColor4f16 mColor;
  uchar mChannel1;
  uchar mChannel2;
  uchar mChannel3;
};
CHECK_SIZEOF(CCEConstant1, 0x40);

class CCEConstant2 : public IElement_Sub2 {
public:
  CCEConstant2(const CColor4f16& color, uchar channel1, CElementTypeReal& value1, uchar channel2,
               CElementTypeReal& value2);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstValue(CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  CColor4f16 mColor;
  uchar mChannel1;
  uchar mChannel2;
};
CHECK_SIZEOF(CCEConstant2, 0x38);

class CCEConstant3 : public IElement_Sub1 {
public:
  CCEConstant3(const CColor4f16& color, uchar channel, CElementTypeReal& value);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool GetConstValue(CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  CColor4f16 mColor;
  uchar mChannel;
};
CHECK_SIZEOF(CCEConstant3, 0x30);

// Asks for the length of a period only when it begins. Two variables keep where it is.
class CCEPulse_SupportsRandomPeriod : public IElement_Sub4 {
public:
  CCEPulse_SupportsRandomPeriod(CElementTypeInt& period1, CElementTypeInt& period2,
                                CElementTypeColor& color1, CElementTypeColor& color2,
                                const NEvaluator::SAddVarAddress& period,
                                const NEvaluator::SAddVarAddress& start);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool IsNodeAddVarRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
  void FinalizeRef(CBuildContext& ctx) override;
  int GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs, NEvaluator::EVarContext context,
                CBuildContext& ctx) const override;

private:
  NEvaluator::SAddVarAddress mPeriod; // the highest bit tells which one it is
  NEvaluator::SAddVarAddress mStart;
};
CHECK_SIZEOF(CCEPulse_SupportsRandomPeriod, 0x40);

class CCEKeyframeEmitter : public CElementKeyframeBase< CColor4f16 > {
public:
  CCEKeyframeEmitter(CInputStream& in, bool loop, int end, int start);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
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
CHECK_SIZEOF(CCEKeyframeEmitter, 0x38);

class CCEKeyframeParticle : public CElementKeyframeBase< CColor4f16 > {
public:
  CCEKeyframeParticle(NParticle::EKeyframeTimeType timeType, CInputStream& in);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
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
CHECK_SIZEOF(CCEKeyframeParticle, 0x30);

class CCEKeyframeInput : public IElement_Sub1 {
public:
  CCEKeyframeInput(CBuildContext& ctx, CInputStream& in, bool loop, int count, float loopStart, float start,
      float rate);
  ~CCEKeyframeInput() override;

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  SKeyframeInput mCurve;
  CElementKeyframeBase< CColor4f16 >::TKeys mKeys;
};
CHECK_SIZEOF(CCEKeyframeInput, 0x48);

class CCEKeyframeWholeSwoosh : public CElementKeyframeWholeSwoosh< CColor4f16 > {
public:
  explicit CCEKeyframeWholeSwoosh(CInputStream& in);
};
CHECK_SIZEOF(CCEKeyframeWholeSwoosh, 0x28);
