#pragma once

#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Particles/CElementArray.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "types.h"

class CERotationSelection : public CElementArray< CQuaternion > {
public:
  CERotationSelection(CElementTypeInt& index, int count);
};
CHECK_SIZEOF(CERotationSelection, 0x30);

class CERotationConst : public IElement {
public:
  inline explicit CERotationConst(const CQuaternion& value)
  : IElement(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationConst), mValue(value) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetConstValue(CQuaternion& out) const override;
  bool IsNodeConst() const override { return true; }
  bool IsNodeUsingTime() const override { return false; }

private:
  CQuaternion mValue;
};
CHECK_SIZEOF(CERotationConst, 0x28);

class CERotationKeepInitial : public IElement_Sub1 {
public:
  inline explicit CERotationKeepInitial(const CElementTypeRotation& a)
  : IElement_Sub1(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationKeepInitial, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool IsNodeInitialOnly() const override { return true; }
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CERotationKeepInitial, 0x20);

class CERotationInitialSwitch : public IElement_Sub2 {
public:
  inline CERotationInitialSwitch(const CElementTypeRotation& a, const CElementTypeRotation& b)
  : IElement_Sub2(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationInitialSwitch, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
  bool ResolveInitialOnlyConflict() override { return false; }
};
CHECK_SIZEOF(CERotationInitialSwitch, 0x28);

class CERotationInverse : public IElement_Sub1 {
public:
  inline explicit CERotationInverse(const CElementTypeRotation& a)
  : IElement_Sub1(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationInverse, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetConstValue(CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CERotationInverse, 0x20);

class CERotationAdd : public IElement_Sub2 {
public:
  inline CERotationAdd(const CElementTypeRotation& a, const CElementTypeRotation& b)
  : IElement_Sub2(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationAdd, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetConstValue(CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CERotationAdd, 0x28);

class CERotationSub : public IElement_Sub2 {
public:
  inline CERotationSub(const CElementTypeRotation& a, const CElementTypeRotation& b)
  : IElement_Sub2(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationSub, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetConstValue(CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CERotationSub, 0x28);

class CERotationNegAdd : public IElement_Sub2 {
public:
  inline CERotationNegAdd(const CElementTypeRotation& a, const CElementTypeRotation& b)
  : IElement_Sub2(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationSub, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetConstValue(CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CERotationNegAdd, 0x28);

class CERotationNegSub : public IElement_Sub2 {
public:
  inline CERotationNegSub(const CElementTypeRotation& a, const CElementTypeRotation& b)
  : IElement_Sub2(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationSub, a, b) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetConstValue(CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CERotationNegSub, 0x28);

class CERotationEuler : public IElement_Sub3 {
public:
  // The order in which the matrices are multiplied. The names are guesses.
  enum ERotationOrder : uchar { kRO_ZYX, kRO_XYZ, kRO_XZY, kRO_YXZ, kRO_YZX, kRO_ZXY };

  inline CERotationEuler(const CElementTypeReal& x, const CElementTypeReal& y,
                         const CElementTypeReal& z, ERotationOrder order)
  : IElement_Sub3(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationEuler, x, y, z)
  , mOrder(order) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetConstValue(CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool ResolveInitialOnlyConflict() override;

  static CQuaternion QuatGeneric(ERotationOrder order, float x, float y, float z); // in radians
  static CQuaternion QuatZYX(float x, float y, float z);

private:
  ERotationOrder mOrder;
};
CHECK_SIZEOF(CERotationEuler, 0x38);

class CERotationEulerXYZ : public IElement_Sub3 {
public:
  inline CERotationEulerXYZ(const CElementTypeReal& a, const CElementTypeReal& b,
                            const CElementTypeReal& c)
  : IElement_Sub3(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationEulerXYZ, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetConstValue(CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool ResolveInitialOnlyConflict() override;
};
CHECK_SIZEOF(CERotationEulerXYZ, 0x30);

class CEBoneRotation : public IElement_Sub1 {
public:
  inline explicit CEBoneRotation(const CElementTypeInt& a)
  : IElement_Sub1(NEvaluator::kVT_Rotation, NEvaluator::kET_EBoneRotation, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CEBoneRotation, 0x20);

class CERotationConditional : public IElement_Sub3 {
public:
  inline CERotationConditional(const CElementTypeBool& a, const CElementTypeRotation& b,
                               const CElementTypeRotation& c)
  : IElement_Sub3(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationConditional, a, b, c) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetConstValue(CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CERotationConditional, 0x30);

class CERotationFromCamera : public IElement {
public:
  inline CERotationFromCamera()
  : IElement(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationFromCamera) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CERotationFromCamera, 0x18);

class CERotationAdditionalValue : public CElementAddVar {
public:
  inline CERotationAdditionalValue(const NEvaluator::SAddVarAddress& address, ushort component)
  : CElementAddVar(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationAdditionalValue, address, component) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }
};
CHECK_SIZEOF(CERotationAdditionalValue, 0x20);

class CERotationParentAdditionalValue : public CElementParentAddlVar {
public:
  inline CERotationParentAdditionalValue(const NEvaluator::SAddVarAddress& address, const CQuaternion& fallback)
  : CElementParentAddlVar(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationParentAdditionalValue, address)
  , mFallback(fallback) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  CQuaternion mFallback; // if there is no such variable
};
CHECK_SIZEOF(CERotationParentAdditionalValue, 0x30);

class CERotationExternalValue : public IElement_Sub1 {
public:
  inline CERotationExternalValue(const CElementTypeRotation& a, int index)
  : IElement_Sub1(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationExternalValue, a)
  , mIndex(index) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mIndex;
};
CHECK_SIZEOF(CERotationExternalValue, 0x28);

class CERotationProxyValue : public IElement_Sub1 {
public:
  inline CERotationProxyValue(const CElementTypeRotation& a, int index)
  : IElement_Sub1(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationProxyValue, a)
  , mIndex(index) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mIndex;
};
CHECK_SIZEOF(CERotationProxyValue, 0x28);

class MPT_CERotationConvertToXLeftYUpZForward : public IElement_Sub1 {
public:
  inline explicit MPT_CERotationConvertToXLeftYUpZForward(const CElementTypeRotation& a)
  : IElement_Sub1(NEvaluator::kVT_Rotation,
                  NEvaluator::kET_MPT_CERotationConvertToXLeftYUpZForward, a) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetConstValue(CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool ResolveInitialOnlyConflict() override;
};
CHECK_SIZEOF(MPT_CERotationConvertToXLeftYUpZForward, 0x20);

// Two axes from vectors, the third from both.
class CERotationFromAxis : public IElement_Sub3 {
public:
  enum EAxisPair { kAP_XY, kAP_YZ, kAP_ZX }; // guess
  enum ERotAxis { kRA_X, kRA_Y, kRA_Z };

  CERotationFromAxis(CElementTypeVector& a, CElementTypeVector& b, CElementTypeRotation& fallback,
                     EAxisPair axes, ERotAxis normalized, ERotAxis rebuilt);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const override;
  bool GetConstValue(CQuaternion& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  uchar mRow1; // places in a matrix, in floats
  uchar mRow2;
  uchar mRow3;
  uchar mNormalizedRow;
  uchar mFrom1;
  uchar mFrom2;
  uchar mRebuiltRow;
  uchar x37_;
};
CHECK_SIZEOF(CERotationFromAxis, 0x38);
