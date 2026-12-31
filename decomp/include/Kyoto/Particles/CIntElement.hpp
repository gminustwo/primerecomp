#pragma once

#include "Kyoto/CStringHashed.hpp"
#include "Kyoto/Particles/CElementArray.hpp"
#include "Kyoto/Particles/CElementKeyframe.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;

class CIESelection : public CElementArray< int > {
public:
  CIESelection(CElementTypeInt& index, int count);
};
CHECK_SIZEOF(CIESelection, 0x30);

class CIEKeyframeInput : public CElementKeyframeBase< int > {
public:
  CIEKeyframeInput(CBuildContext& ctx, const SKeyframeDataHeader& header, CInputStream& in);
  ~CIEKeyframeInput() override;

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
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
CHECK_SIZEOF(CIEKeyframeInput, 0x48);

class CIESecondsToTicks : public IElement_Sub1 {
public:
  explicit CIESecondsToTicks(CElementTypeReal& a);
  ~CIESecondsToTicks() override;

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
};
CHECK_SIZEOF(CIESecondsToTicks, 0x20);

class CIEElapsedTicks : public IElement {
public:
  explicit CIEElapsedTicks(NEvaluator::EVarContextTime context);
  ~CIEElapsedTicks() override;

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;

private:
  NEvaluator::EVarContextTime mContext;
};
CHECK_SIZEOF(CIEElapsedTicks, 0x20);

class CIEConstant : public IElement {
public:
  inline explicit CIEConstant(int value)
  : IElement(NEvaluator::kVT_Int, NEvaluator::kET_IEConstant), mValue(value) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
  bool IsNodeConst() const override { return true; }
  bool IsNodeUsingTime() const override { return false; }

  void SetValue(int value);

private:
  int mValue;
};
CHECK_SIZEOF(CIEConstant, 0x20);

class CIEAdd : public IElement_Sub2 {
public:
  inline CIEAdd(const CElementTypeInt& a, const CElementTypeInt& b)
  : IElement_Sub2(NEvaluator::kVT_Int, NEvaluator::kET_IEAdd, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CIEAdd, 0x28);

class CIESubtract : public IElement_Sub2 {
public:
  inline CIESubtract(const CElementTypeInt& a, const CElementTypeInt& b)
  : IElement_Sub2(NEvaluator::kVT_Int, NEvaluator::kET_IESubtract, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CIESubtract, 0x28);

class CIEMultiply : public IElement_Sub2 {
public:
  inline CIEMultiply(const CElementTypeInt& a, const CElementTypeInt& b)
  : IElement_Sub2(NEvaluator::kVT_Int, NEvaluator::kET_IEMultiply, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CIEMultiply, 0x28);

class CIEDivide : public IElement_Sub2 {
public:
  inline CIEDivide(const CElementTypeInt& a, const CElementTypeInt& b)
  : IElement_Sub2(NEvaluator::kVT_Int, NEvaluator::kET_IEDivide, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CIEDivide, 0x28);

class CIEModulus : public IElement_Sub2 {
public:
  inline CIEModulus(const CElementTypeInt& a, const CElementTypeInt& b)
  : IElement_Sub2(NEvaluator::kVT_Int, NEvaluator::kET_IEModulus, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CIEModulus, 0x28);

class CIEAbsoluteValue : public IElement_Sub1 {
public:
  inline explicit CIEAbsoluteValue(const CElementTypeInt& a)
  : IElement_Sub1(NEvaluator::kVT_Int, NEvaluator::kET_IEAbsoluteValue, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CIEAbsoluteValue, 0x20);

class CIEAdditionalValue : public CElementAddVar {
public:
  inline CIEAdditionalValue(const NEvaluator::SAddVarAddress& address, ushort component)
  : CElementAddVar(NEvaluator::kVT_Int, NEvaluator::kET_IEAdditionalValue, address, component) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CIEAdditionalValue, 0x20);

class CIEParentAdditionalValue : public CElementParentAddlVar {
public:
  inline CIEParentAdditionalValue(const NEvaluator::SAddVarAddress& address, int fallback)
  : CElementParentAddlVar(NEvaluator::kVT_Int, NEvaluator::kET_IEParentAdditionalValue, address)
  , mFallback(fallback) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mFallback; // if there is no such variable
};
CHECK_SIZEOF(CIEParentAdditionalValue, 0x28);

class CIETopmostAdditionalValue : public CElementParentAddlVar {
public:
  inline CIETopmostAdditionalValue(const NEvaluator::SAddVarAddress& address, int fallback)
  : CElementParentAddlVar(NEvaluator::kVT_Int, NEvaluator::kET_IETopmostAdditionalValue, address)
  , mFallback(fallback) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mFallback; // if there is no such variable
};
CHECK_SIZEOF(CIETopmostAdditionalValue, 0x28);

// The number of a bone, or of a flag of the character, from its name.
class CIEBoneIndex : public IElement {
public:
  inline CIEBoneIndex(const CStringHashedCase& name, bool canMirror)
  : IElement(NEvaluator::kVT_Int, NEvaluator::kET_IEBoneIndex)
  , mId(-1)
  , mMirroredId(-1)
  , mCanMirror(canMirror)
  , mName(name) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

  bool CacheValues(const NEvaluator::CVarContext& ctx) const;

private:
  mutable int mId; // -1: not looked up yet
  mutable int mMirroredId;
  bool mCanMirror; // to the bone on the other side when the system is mirrored
  CStringHashedCase mName;
};
CHECK_SIZEOF(CIEBoneIndex, 0x48);

class CIERandom : public IElement_Sub2 {
public:
  inline CIERandom(const CElementTypeInt& a, const CElementTypeInt& b)
  : IElement_Sub2(NEvaluator::kVT_Int, NEvaluator::kET_IERandom, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CIERandom, 0x28);

class CIERandomConstant : public IElement {
public:
  inline CIERandomConstant(int min, int max)
  : IElement(NEvaluator::kVT_Int, NEvaluator::kET_IERandomConstant), mMin(min), mMax(max) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mMin;
  int mMax;
};

class CIERandom2 : public IElement {
public:
  inline CIERandom2()
  : IElement(NEvaluator::kVT_Int, NEvaluator::kET_IERandom2) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};

class MPT_CIERandom : public IElement_Sub2 {
public:
  inline MPT_CIERandom(const CElementTypeInt& a, const CElementTypeInt& b)
  : IElement_Sub2(NEvaluator::kVT_Int, NEvaluator::kET_MPT_CIERandom, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(MPT_CIERandom, 0x28);

class CIEImpulse : public IElement_Sub1 {
public:
  inline explicit CIEImpulse(const CElementTypeInt& a)
  : IElement_Sub1(NEvaluator::kVT_Int, NEvaluator::kET_IEImpulse, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CIEImpulse, 0x20);

class CIETimescale : public IElement_Sub1 {
public:
  inline explicit CIETimescale(const CElementTypeReal& a)
  : IElement_Sub1(NEvaluator::kVT_Int, NEvaluator::kET_IETimescale, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CIETimescale, 0x20);

class CIEChain : public IElement_Sub2 {
public:
  inline CIEChain(const CElementTypeInt& a, const CElementTypeInt& b)
  : IElement_Sub2(NEvaluator::kVT_Int, NEvaluator::kET_IEChain, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CIEInitialRandom : public IElement_Sub2 {
public:
  inline CIEInitialRandom(const CElementTypeInt& a, const CElementTypeInt& b)
  : IElement_Sub2(NEvaluator::kVT_Int, NEvaluator::kET_IEInitialRandom, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeInitialOnly() const override { return true; }
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CIEInitialRandom, 0x28);

class CIEInitialRandomConstant : public IElement {
public:
  inline CIEInitialRandomConstant(int min, int max)
  : IElement(NEvaluator::kVT_Int, NEvaluator::kET_IEInitialRandomConstant), mMin(min), mMax(max) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeInitialOnly() const override { return true; }
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mMin;
  int mMax;
};

class CIETimeChain : public IElement_Sub3 {
public:
  inline CIETimeChain(const CElementTypeInt& a, const CElementTypeInt& b, const CElementTypeInt& c)
  : IElement_Sub3(NEvaluator::kVT_Int, NEvaluator::kET_IETimeChain, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CIETimeChain, 0x30);

class CIEMaxConstant : public IElement_Sub1 {
public:
  inline CIEMaxConstant(const CElementTypeInt& a, int constant)
  : IElement_Sub1(NEvaluator::kVT_Int, NEvaluator::kET_IEMaxConstant, a), mConstant(constant) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  int mConstant;
};

class CIEMinConstant : public IElement_Sub1 {
public:
  inline CIEMinConstant(const CElementTypeInt& a, int constant)
  : IElement_Sub1(NEvaluator::kVT_Int, NEvaluator::kET_IEMinConstant, a), mConstant(constant) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  int mConstant;
};

class CIEClamp : public IElement_Sub3 {
public:
  inline CIEClamp(const CElementTypeInt& a, const CElementTypeInt& b, const CElementTypeInt& c)
  : IElement_Sub3(NEvaluator::kVT_Int, NEvaluator::kET_IEClamp, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CIEClamp, 0x30);

class CIEClampConstant : public IElement_Sub1 {
public:
  inline CIEClampConstant(const CElementTypeInt& a, int min, int max)
  : IElement_Sub1(NEvaluator::kVT_Int, NEvaluator::kET_IEClampConstant, a), mMin(min), mMax(max) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  int mMin;
  int mMax;
};

class CIEPulse : public IElement_Sub4 {
public:
  inline CIEPulse(const CElementTypeInt& a, const CElementTypeInt& b, const CElementTypeInt& c,
                  const CElementTypeInt& d)
  : IElement_Sub4(NEvaluator::kVT_Int, NEvaluator::kET_IEPulse, a, b, c, d) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CIEPulse, 0x38);

class CIERealToInt : public IElement_Sub1 {
public:
  inline explicit CIERealToInt(const CElementTypeReal& a)
  : IElement_Sub1(NEvaluator::kVT_Int, NEvaluator::kET_IERealToInt, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CIERealToInt, 0x20);

class CIERealToIntScaled : public IElement_Sub2 {
public:
  inline CIERealToIntScaled(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Int, NEvaluator::kET_IERealToIntScaled, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool GetConstValue(int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CIEGetParticleCountRecursiveGeneric : public IElement {
public:
  inline CIEGetParticleCountRecursiveGeneric()
  : IElement(NEvaluator::kVT_Int, NEvaluator::kET_IEGetParticleCountRecursiveGeneric) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CIEGetParticleCountRecursiveGeneric, 0x18);

class CIEGetTotalCreatedParticleCount : public IElement {
public:
  inline CIEGetTotalCreatedParticleCount()
  : IElement(NEvaluator::kVT_Int, NEvaluator::kET_IEGetTotalCreatedParticleCount) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CIEGetTotalCreatedParticleCount, 0x18);

class CIEEmitterTime : public IElement {
public:
  inline CIEEmitterTime()
  : IElement(NEvaluator::kVT_Int, NEvaluator::kET_IEEmitterTime) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CIEEmitterTime, 0x18);

class CIEKeepInitial : public IElement_Sub1 {
public:
  inline explicit CIEKeepInitial(const CElementTypeInt& a)
  : IElement_Sub1(NEvaluator::kVT_Int, NEvaluator::kET_IEKeepInitial, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeInitialOnly() const override { return true; }
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CIEKeepInitial, 0x20);

class CIEInitialSwitch : public IElement_Sub2 {
public:
  inline CIEInitialSwitch(const CElementTypeInt& a, const CElementTypeInt& b)
  : IElement_Sub2(NEvaluator::kVT_Int, NEvaluator::kET_IEInitialSwitch, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CIEInitialSwitch, 0x28);

class CIEParticleCreationTime : public IElement {
public:
  inline CIEParticleCreationTime()
  : IElement(NEvaluator::kVT_Int, NEvaluator::kET_IEParticleCreationTime) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CIEParticleCreationTime, 0x18);

class CIEParticleDeathTime : public IElement {
public:
  inline CIEParticleDeathTime()
  : IElement(NEvaluator::kVT_Int, NEvaluator::kET_IEParticleDeathTime) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CIEParticleDeathTime, 0x18);

class CIEDeath : public IElement_Sub2 {
public:
  inline CIEDeath(const CElementTypeInt& a, const CElementTypeInt& b)
  : IElement_Sub2(NEvaluator::kVT_Int, NEvaluator::kET_IEDeath, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return true; }
};
CHECK_SIZEOF(CIEDeath, 0x28);

class CIEFrameIndexFromAnimationTime : public IElement_Sub3 {
public:
  inline CIEFrameIndexFromAnimationTime(const CElementTypeInt& a, const CElementTypeInt& b,
                                        const CElementTypeInt& c, bool loop)
  : IElement_Sub3(NEvaluator::kVT_Int, NEvaluator::kET_IEFrameIndexFromAnimationTime, a, b, c)
  , mLoop(loop) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }

private:
  bool mLoop;
};
CHECK_SIZEOF(CIEFrameIndexFromAnimationTime, 0x38);

class CIEKeyframeEmitter : public CElementKeyframeBase< int > {
public:
  CIEKeyframeEmitter(const SKeyframeDataHeader& header, CInputStream& in);

  static CIEKeyframeEmitter* LoadFromStream(CInputStream& in);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  NParticle::EKeyframeTimeType GetTimeSpace() const override {
    return mTimeType;
  }

private:
  NParticle::EKeyframeTimeType mTimeType;
  int x2c_;
  bool mLoop;
  bool x31_;
  int mEnd;
  int mStart;
};
CHECK_SIZEOF(CIEKeyframeEmitter, 0x40);

class CIEKeyframeWholeSwoosh : public CElementKeyframeWholeSwoosh< int > {
public:
  explicit CIEKeyframeWholeSwoosh(CInputStream& in);
};
CHECK_SIZEOF(CIEKeyframeWholeSwoosh, 0x28);
