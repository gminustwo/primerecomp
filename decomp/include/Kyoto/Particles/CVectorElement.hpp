#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CElementArray.hpp"
#include "Kyoto/Particles/CElementKeyframe.hpp"
#include "Kyoto/Particles/CSectionedElementData.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Threads/CMutex.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;

class CVESelection : public CElementArray< CVector3f > {
public:
  CVESelection(CElementTypeInt& index, int count);
};
CHECK_SIZEOF(CVESelection, 0x30);

class CVEConstant : public IElement_Sub3 {
public:
  inline CVEConstant(const CElementTypeReal& a, const CElementTypeReal& b,
                     const CElementTypeReal& c)
  : IElement_Sub3(NEvaluator::kVT_Vector, NEvaluator::kET_VEConstant, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool ResolveInitialOnlyConflict() override;
};
CHECK_SIZEOF(CVEConstant, 0x30);

class CVERealToVector : public IElement_Sub1 {
public:
  inline explicit CVERealToVector(const CElementTypeReal& a)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VERealToVector, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVERealToVector, 0x20);

class CVEFastConstant : public IElement {
public:
  inline explicit CVEFastConstant(const CVector3f& value)
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VEFastConstant), mValue(value) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeConst() const override { return true; }
  bool IsNodeUsingTime() const override { return false; }

private:
  CVector3f mValue;
};
CHECK_SIZEOF(CVEFastConstant, 0x28);

class CVEAdd : public IElement_Sub2 {
public:
  inline CVEAdd(const CElementTypeVector& a, const CElementTypeVector& b)
  : IElement_Sub2(NEvaluator::kVT_Vector, NEvaluator::kET_VEAdd, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVEAdd, 0x28);

class CVESubtract : public IElement_Sub2 {
public:
  inline CVESubtract(const CElementTypeVector& a, const CElementTypeVector& b)
  : IElement_Sub2(NEvaluator::kVT_Vector, NEvaluator::kET_VESubtract, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVESubtract, 0x28);

class CVEMultiply : public IElement_Sub2 {
public:
  inline CVEMultiply(const CElementTypeVector& a, const CElementTypeVector& b)
  : IElement_Sub2(NEvaluator::kVT_Vector, NEvaluator::kET_VEMultiply, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVEMultiply, 0x28);

class CVEAbsoluteValue : public IElement_Sub1 {
public:
  inline explicit CVEAbsoluteValue(const CElementTypeVector& a)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VEAbsoluteValue, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVEAbsoluteValue, 0x20);

class CVEScale : public IElement_Sub2 {
public:
  inline CVEScale(const CElementTypeVector& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Vector, NEvaluator::kET_VEScale, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVEScale, 0x28);

class CVEReciprocal : public IElement_Sub1 {
public:
  inline explicit CVEReciprocal(const CElementTypeVector& a)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VEReciprocal, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CVENormalizeVector : public IElement_Sub1 {
public:
  inline explicit CVENormalizeVector(const CElementTypeVector& a)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VENormalizeVector, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVENormalizeVector, 0x20);

class CVECross : public IElement_Sub2 {
public:
  inline CVECross(const CElementTypeVector& a, const CElementTypeVector& b)
  : IElement_Sub2(NEvaluator::kVT_Vector, NEvaluator::kET_VECross, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVECross, 0x28);

class CVEKeepInitial : public IElement_Sub1 {
public:
  inline explicit CVEKeepInitial(const CElementTypeVector& a)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VEKeepInitial, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeInitialOnly() const override { return true; }
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEKeepInitial, 0x20);

class CVEInitialSwitch : public IElement_Sub2 {
public:
  inline CVEInitialSwitch(const CElementTypeVector& a, const CElementTypeVector& b)
  : IElement_Sub2(NEvaluator::kVT_Vector, NEvaluator::kET_VEInitialSwitch, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CVEInitialSwitch, 0x28);

class CVETimeChain : public IElement_Sub3 {
public:
  inline CVETimeChain(const CElementTypeVector& a, const CElementTypeVector& b,
                      const CElementTypeInt& c)
  : IElement_Sub3(NEvaluator::kVT_Vector, NEvaluator::kET_VETimeChain, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CVETimeChain, 0x30);

class CVERandomVector : public IElement_Sub1 {
public:
  inline explicit CVERandomVector(const CElementTypeReal& a)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VERandomVector, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVERandomVector, 0x20);

class CVEAngleCone : public IElement_Sub4 {
public:
  inline CVEAngleCone(const CElementTypeRotation& a, const CElementTypeReal& b,
                      const CElementTypeReal& c, const CElementTypeReal& d)
  : IElement_Sub4(NEvaluator::kVT_Vector, NEvaluator::kET_VEAngleCone, a, b, c, d) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CVEAngleCone, 0x38);

class CVEAngleConeMinMax : public IElement_Sub4 {
public:
  inline CVEAngleConeMinMax(const CElementTypeRotation& a, const CElementTypeReal& b,
                            const CElementTypeReal& c, const CElementTypeReal& d)
  : IElement_Sub4(NEvaluator::kVT_Vector, NEvaluator::kET_VEAngleConeMinMax, a, b, c, d) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEAngleConeMinMax, 0x38);

// Each particle in another section of a cone.
class CVEAngleConeMinMaxWithVariance : public IElement_Sub8 {
public:
  inline CVEAngleConeMinMaxWithVariance(
      const CElementTypeRotation& rotation, const CElementTypeReal& minAngle,
      const CElementTypeReal& maxAngle, const CElementTypeReal& length,
      const CElementTypeInt& angleSections, const CElementTypeReal& angleVariance,
      const CElementTypeInt& aroundSections, const CElementTypeReal& aroundVariance)
  : IElement_Sub8(NEvaluator::kVT_Vector, NEvaluator::kET_VEAngleConeMinMaxWithVariance, rotation,
                  minAngle, maxAngle, length, angleSections, angleVariance, aroundSections,
                  aroundVariance) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool Compile(CBuildContext& ctx, IElement* parent) override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  void FinalizeRef(CBuildContext& ctx) override;

  CSectionedElementData mSections;
};
CHECK_SIZEOF(CVEAngleConeMinMaxWithVariance, 0x68);

class CVEAngleCone_Deprecated : public IElement_Sub5 {
public:
  inline CVEAngleCone_Deprecated(const CElementTypeReal& a, const CElementTypeReal& b,
                                 const CElementTypeReal& c, const CElementTypeReal& d,
                                 const CElementTypeReal& e)
  : IElement_Sub5(NEvaluator::kVT_Vector, NEvaluator::kET_VEAngleCone, a, b, c, d, e) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEAngleCone_Deprecated, 0x40);

class MPT_CVEAngleCone : public IElement_Sub5 {
public:
  inline MPT_CVEAngleCone(const CElementTypeReal& a, const CElementTypeReal& b,
                          const CElementTypeReal& c, const CElementTypeReal& d,
                          const CElementTypeReal& e)
  : IElement_Sub5(NEvaluator::kVT_Vector, NEvaluator::kET_MPT_CVEAngleCone, a, b, c, d, e) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(MPT_CVEAngleCone, 0x40);

class CVERotateVector : public IElement_Sub2 {
public:
  inline CVERotateVector(const CElementTypeRotation& a, const CElementTypeVector& b)
  : IElement_Sub2(NEvaluator::kVT_Vector, NEvaluator::kET_VERotateVector, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVERotateVector, 0x28);

class CVEInvRotateVector : public IElement_Sub2 {
public:
  inline CVEInvRotateVector(const CElementTypeRotation& a, const CElementTypeVector& b)
  : IElement_Sub2(NEvaluator::kVT_Vector, NEvaluator::kET_VEInvRotateVector, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVEInvRotateVector, 0x28);

class CVEPulse : public IElement_Sub4 {
public:
  inline CVEPulse(const CElementTypeInt& a, const CElementTypeInt& b, const CElementTypeVector& c,
                  const CElementTypeVector& d)
  : IElement_Sub4(NEvaluator::kVT_Vector, NEvaluator::kET_VEPulse, a, b, c, d) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CVEPulse, 0x38);

class CVEParticleSystemSpaceLocation_PART : public IElement {
public:
  inline CVEParticleSystemSpaceLocation_PART()
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VEParticleSystemSpaceLocation_PART) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};

class CVEParticleSystemSpaceLocation_SWSH : public IElement {
public:
  inline CVEParticleSystemSpaceLocation_SWSH()
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VEParticleSystemSpaceLocation_SWSH) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};

class CVEParticleEmitterSpaceLocation : public IElement_Sub1 {
public:
  inline explicit CVEParticleEmitterSpaceLocation(const CElementTypeVector& a)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VEParticleEmitterSpaceLocation, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEParticleEmitterSpaceLocation, 0x20);

class CVEParticleWorldSpaceLocation : public IElement_Sub1 {
public:
  inline explicit CVEParticleWorldSpaceLocation(const CElementTypeVector& a)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VEParticleWorldSpaceLocation, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEParticleWorldSpaceLocation, 0x20);

class CVEParticleOldLocation : public IElement {
public:
  inline CVEParticleOldLocation()
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VEParticleOldLocation) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEParticleOldLocation, 0x18);

class CVEParticleVelocity_PART : public IElement {
public:
  inline CVEParticleVelocity_PART()
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VEParticleVelocity_PART) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};

class CVEParticleVelocity_SWSH : public IElement {
public:
  inline CVEParticleVelocity_SWSH()
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VEParticleVelocity_SWSH) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};

class CVEParticleLocationDelta : public IElement {
public:
  inline CVEParticleLocationDelta()
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VEParticleLocationDelta) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEParticleLocationDelta, 0x18);

class CVEInternalOrientationForward : public IElement {
public:
  inline CVEInternalOrientationForward()
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VEInternalOrientationForward) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEInternalOrientationForward, 0x18);

class CVEInternalOrientationUp : public IElement {
public:
  inline CVEInternalOrientationUp()
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VEInternalOrientationUp) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEInternalOrientationUp, 0x18);

class CVEInternalOrientationRight : public IElement {
public:
  inline CVEInternalOrientationRight()
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VEInternalOrientationRight) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEInternalOrientationRight, 0x18);

class CVEAdditionalValue : public CElementAddVar {
public:
  inline CVEAdditionalValue(const NEvaluator::SAddVarAddress& address, ushort component)
  : CElementAddVar(NEvaluator::kVT_Vector, NEvaluator::kET_VEAdditionalValue, address, component) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEAdditionalValue, 0x20);

class CVEParentAdditionalValue : public CElementParentAddlVar {
public:
  inline CVEParentAdditionalValue(const NEvaluator::SAddVarAddress& address, const CVector3f& fallback)
  : CElementParentAddlVar(NEvaluator::kVT_Vector, NEvaluator::kET_VEParentAdditionalValue, address)
  , mFallback(fallback) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  CVector3f mFallback; // if there is no such variable
};
CHECK_SIZEOF(CVEParentAdditionalValue, 0x30);

class CVETopmostAdditionalValue : public CElementParentAddlVar {
public:
  inline CVETopmostAdditionalValue(const NEvaluator::SAddVarAddress& address, const CVector3f& fallback)
  : CElementParentAddlVar(NEvaluator::kVT_Vector, NEvaluator::kET_VETopmostAdditionalValue, address)
  , mFallback(fallback) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  CVector3f mFallback; // if there is no such variable
};
CHECK_SIZEOF(CVETopmostAdditionalValue, 0x30);

class CVEOrderAfter : public IElement_Sub2 {
public:
  inline CVEOrderAfter(const CElementTypeVector& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Vector, NEvaluator::kET_VEOrderAfter, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEOrderAfter, 0x28);

class CVEConditional : public IElement_Sub3 {
public:
  inline CVEConditional(const CElementTypeBool& a, const CElementTypeVector& b,
                        const CElementTypeVector& c)
  : IElement_Sub3(NEvaluator::kVT_Vector, NEvaluator::kET_VEConditional, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVEConditional, 0x30);

class CVECameraPositionInWorldSpace : public IElement {
public:
  inline CVECameraPositionInWorldSpace()
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VECameraPositionInWorldSpace) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVECameraPositionInWorldSpace, 0x18);

class CVEBonePosition : public IElement_Sub1 {
public:
  inline explicit CVEBonePosition(const CElementTypeInt& a)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VEBonePosition, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEBonePosition, 0x20);

class CVEBoneScale : public IElement_Sub1 {
public:
  inline explicit CVEBoneScale(const CElementTypeInt& a)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VEBonePosition, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEBoneScale, 0x20);

class CVEExternalValue : public IElement_Sub1 {
public:
  inline CVEExternalValue(const CElementTypeVector& a, int index)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VEExternalValue, a), mIndex(index) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mIndex;
};
CHECK_SIZEOF(CVEExternalValue, 0x28);

class CVEProxyValue : public IElement_Sub1 {
public:
  inline CVEProxyValue(const CElementTypeVector& a, int index)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_VEProxyValue, a), mIndex(index) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mIndex;
};
CHECK_SIZEOF(CVEProxyValue, 0x28);

class CVENormalizedCompensatedVelocity : public IElement {
public:
  inline CVENormalizedCompensatedVelocity()
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VENormalizedCompensatedVelocity) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVENormalizedCompensatedVelocity, 0x18);

// How far a place moved since the last time, both in variables.
class CVEVelocityCalc : public IElement {
public:
  inline CVEVelocityCalc(const NEvaluator::SAddVarAddress& now,
                         const NEvaluator::SAddVarAddress& last)
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VEVelocityCalc), mNow(now), mLast(last) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeAddVarRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  void FinalizeRef(CBuildContext& ctx) override;
  int GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs, NEvaluator::EVarContext context,
                CBuildContext& ctx) const override;

private:
  NEvaluator::SAddVarAddress mNow;
  NEvaluator::SAddVarAddress mLast;
};
CHECK_SIZEOF(CVEVelocityCalc, 0x20);

class CVESwooshDirection : public IElement {
public:
  inline CVESwooshDirection()
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VESwooshDirection) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeParticlePropertyRef() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};

class CVESwooshSplineNodeOffset : public IElement_Sub2 {
public:
  inline CVESwooshSplineNodeOffset(const CElementTypeReal& a, const CElementTypeReal& b)
  : IElement_Sub2(NEvaluator::kVT_Vector, NEvaluator::kET_VESwooshSplineNodeOffset, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVESwooshSplineNodeOffset, 0x28);

class MPT_CVEConvertToXLeftYUpZForward : public IElement_Sub1 {
public:
  inline explicit MPT_CVEConvertToXLeftYUpZForward(const CElementTypeVector& a)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_MPT_CVEConvertToXLeftYUpZForward, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool ResolveInitialOnlyConflict() override;
};
CHECK_SIZEOF(MPT_CVEConvertToXLeftYUpZForward, 0x20);

class MPT_CVEConvertScaleToXLeftYUpZForward : public IElement_Sub1 {
public:
  inline explicit MPT_CVEConvertScaleToXLeftYUpZForward(const CElementTypeVector& a)
  : IElement_Sub1(NEvaluator::kVT_Vector, NEvaluator::kET_MPT_CVEConvertScaleToXLeftYUpZForward,
                  a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool ResolveInitialOnlyConflict() override;
};
CHECK_SIZEOF(MPT_CVEConvertScaleToXLeftYUpZForward, 0x20);

class CVECurlNoise_Perlin3d : public IElement_Sub4 {
public:
  inline CVECurlNoise_Perlin3d(const CElementTypeVector& a, const CElementTypeReal& b,
                               const CElementTypeVector& c, const CElementTypeVectorField& d)
  : IElement_Sub4(NEvaluator::kVT_Vector, NEvaluator::kET_VECurlNoise_Perlin3d, a, b, c, d) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CVECurlNoise_PerlinOctave3d : public IElement_Sub5 {
public:
  inline CVECurlNoise_PerlinOctave3d(const CElementTypeVector& a, const CElementTypeReal& b,
                                     const CElementTypeInt& c, const CElementTypeReal& d,
                                     const CElementTypeVector& e)
  : IElement_Sub5(NEvaluator::kVT_Vector, NEvaluator::kET_VECurlNoise_PerlinOctave3d, a, b, c, d,
                  e) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CVECurlNoise_Perlin2dSliceXY : public IElement_Sub3 {
public:
  inline CVECurlNoise_Perlin2dSliceXY(const CElementTypeVector& a, const CElementTypeReal& b,
                                      const CElementTypeVector& c)
  : IElement_Sub3(NEvaluator::kVT_Vector, NEvaluator::kET_VECurlNoise_Perlin2dSliceXY, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CVECurlNoise_PerlinOctave2dSliceXY : public IElement_Sub5 {
public:
  inline CVECurlNoise_PerlinOctave2dSliceXY(const CElementTypeVector& a, const CElementTypeReal& b,
                                            const CElementTypeInt& c, const CElementTypeReal& d,
                                            const CElementTypeVector& e)
  : IElement_Sub5(NEvaluator::kVT_Vector, NEvaluator::kET_VECurlNoise_PerlinOctave2dSliceXY, a, b,
                  c, d, e) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CVECurlNoise_Perlin2dSliceXZ : public IElement_Sub3 {
public:
  inline CVECurlNoise_Perlin2dSliceXZ(const CElementTypeVector& a, const CElementTypeReal& b,
                                      const CElementTypeVector& c)
  : IElement_Sub3(NEvaluator::kVT_Vector, NEvaluator::kET_VECurlNoise_Perlin2dSliceXZ, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CVECurlNoise_PerlinOctave2dSliceXZ : public IElement_Sub5 {
public:
  inline CVECurlNoise_PerlinOctave2dSliceXZ(const CElementTypeVector& a, const CElementTypeReal& b,
                                            const CElementTypeInt& c, const CElementTypeReal& d,
                                            const CElementTypeVector& e)
  : IElement_Sub5(NEvaluator::kVT_Vector, NEvaluator::kET_VECurlNoise_PerlinOctave2dSliceXZ, a, b,
                  c, d, e) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CVECurlNoise_Perlin2dSliceYZ : public IElement_Sub3 {
public:
  inline CVECurlNoise_Perlin2dSliceYZ(const CElementTypeVector& a, const CElementTypeReal& b,
                                      const CElementTypeVector& c)
  : IElement_Sub3(NEvaluator::kVT_Vector, NEvaluator::kET_VECurlNoise_Perlin2dSliceYZ, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CVECurlNoise_PerlinOctave2dSliceYZ : public IElement_Sub5 {
public:
  inline CVECurlNoise_PerlinOctave2dSliceYZ(const CElementTypeVector& a, const CElementTypeReal& b,
                                            const CElementTypeInt& c, const CElementTypeReal& d,
                                            const CElementTypeVector& e)
  : IElement_Sub5(NEvaluator::kVT_Vector, NEvaluator::kET_VECurlNoise_PerlinOctave2dSliceYZ, a, b,
                  c, d, e) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};

class CVEDominantLightDirectionInWorldSpace : public IElement {
public:
  inline CVEDominantLightDirectionInWorldSpace()
  : IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VEDominantLightDirectionInWorldSpace) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVEDominantLightDirectionInWorldSpace, 0x18);

// A random place in a circle at the end of a vector.
class CVECone : public IElement_Sub1 {
public:
  CVECone(const CVector3f& direction, CElementTypeReal& radius);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  CVector3f mDirection;
  CVector3f mXAxis;
  CVector3f mYAxis;
};
CHECK_SIZEOF(CVECone, 0x48);

// A random place in a circle at the end of a vector. The circle is laid out for the first particle.
class MPT_CVECone : public IElement_Sub2 {
public:
  MPT_CVECone(CElementTypeVector& direction, CElementTypeReal& radius);
  ~MPT_CVECone() override;

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  mutable CMutex mMutex;
  mutable CVector3f mXAxis;
  mutable CVector3f mYAxis;
  mutable bool mHasAxes;
};
CHECK_SIZEOF(MPT_CVECone, 0x68);

// Around in a circle with time.
class CVECircle : public IElement_Sub4 {
public:
  CVECircle(CElementTypeVector& center, const CVector3f& normal, CElementTypeReal& startAngle,
            CElementTypeReal& speed, CElementTypeReal& radius);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  CVector3f mXAxis;
  CVector3f mYAxis;
};
CHECK_SIZEOF(CVECircle, 0x50);

// Each particle in another section of a circle.
class CVECircleWithVariance : public IElement_Sub5 {
public:
  CVECircleWithVariance(CElementTypeVector& center, const CVector3f& normal,
                        CElementTypeReal& startAngle, CElementTypeInt& sections,
                        CElementTypeReal& variance, CElementTypeReal& radius);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool Compile(CBuildContext& ctx, IElement* parent) override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  void FinalizeRef(CBuildContext& ctx) override;

  CVector3f mXAxis;
  CVector3f mYAxis;
  CSectionedElementData mSections;
};
CHECK_SIZEOF(CVECircleWithVariance, 0x68);

// Around in a circle with time, and a random bit away from it.
class CVECircleCluster : public IElement_Sub2 {
public:
  CVECircleCluster(CElementTypeVector& center, const CVector3f& normal, int steps,
                   CElementTypeReal& spread);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  CVector3f mXAxis;
  CVector3f mYAxis;
  float mAngleStep;
};
CHECK_SIZEOF(CVECircleCluster, 0x48);

// Each particle in another section of a line.
class CVELineWithVariance : public IElement_Sub4 {
public:
  CVELineWithVariance(CElementTypeVector& from, CElementTypeVector& to, CElementTypeInt& sections,
                      CElementTypeReal& variance);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool Compile(CBuildContext& ctx, IElement* parent) override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  void FinalizeRef(CBuildContext& ctx) override;

  CSectionedElementData mSections;
};
CHECK_SIZEOF(CVELineWithVariance, 0x48);

// Unlike its name also by the particle's time and along a swoosh.
class CVEKeyframeEmitter : public IElement {
public:
  explicit CVEKeyframeEmitter(CInputStream& in);
  ~CVEKeyframeEmitter() override;

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

  inline NParticle::EKeyframeTimeType GetTimeSpace() const { return mTimeType; }

private:
  NParticle::EKeyframeTimeType mTimeType;
  int x1c_;
  bool mLoop;
  bool x21_;
  int mEnd;
  int mStart;
  CElementKeyframeBase< CVector3f >::TKeys mKeys;
};
CHECK_SIZEOF(CVEKeyframeEmitter, 0x40);

class CVEKeyframeInput : public IElement_Sub1 {
public:
  CVEKeyframeInput(CBuildContext& ctx, CInputStream& in, bool loop, int count, float loopStart, float start,
      float rate);
  ~CVEKeyframeInput() override;

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  SKeyframeInput mCurve;
  CElementKeyframeBase< CVector3f >::TKeys mKeys;
};
CHECK_SIZEOF(CVEKeyframeInput, 0x48);

class CVEColorToVector : public IElement_Sub1 {
public:
  explicit CVEColorToVector(CElementTypeColor& a);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool GetConstValue(CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVEColorToVector, 0x20);

// The inputs come when it is compiled: the system's place, rotation and scale.
class CVECameraPositionInSystemSpace : public IElement_Sub3 {
public:
  CVECameraPositionInSystemSpace();

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool Compile(CBuildContext& ctx, IElement* parent) override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CVECameraPositionInSystemSpace, 0x30);

class CVEKeyframeWholeSwoosh : public CElementKeyframeWholeSwoosh< CVector3f > {
public:
  explicit CVEKeyframeWholeSwoosh(CInputStream& in);
};
CHECK_SIZEOF(CVEKeyframeWholeSwoosh, 0x28);
