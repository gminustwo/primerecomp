#include "Kyoto/Particles/CRotationElement.hpp"

#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/SinCos.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleMath.hpp"
#include "Kyoto/Particles/CParticleValues.hpp"
#include "Kyoto/Particles/IParticleChar.hpp"
#include "Kyoto/Particles/NElementUtils.hpp"

using NEvaluator::CVarContext;

static const float skDegreesToRadians = 0.017453292f;

static inline CQuaternion Conjugate(const CQuaternion& q) {
  return CQuaternion(q.GetScalar(), -q.GetVector());
}

bool CERotationConst::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  out = mValue;
  return true;
}

bool CERotationKeepInitial::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  if (frame != 0) {
    return false;
  }
  return mInput1->GetValue(ctx, frame, out);
}

bool CERotationInitialSwitch::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  if (frame == 0) {
    return mInput1->GetValue(ctx, frame, out);
  }
  return mInput2->GetValue(ctx, frame - 1, out);
}

bool CERotationInverse::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  CQuaternion a = CQuaternion::sNoRotation;
  if (!mInput1->GetValue(ctx, frame, a)) {
    return false;
  }
  out = Conjugate(a);
  return true;
}

bool CERotationInverse::GetConstValue(CQuaternion& out) const {
  CQuaternion a = CQuaternion::sNoRotation;
  if (!mInput1->GetConstValue(a)) {
    return false;
  }
  out = Conjugate(a);
  return true;
}

bool CERotationAdd::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  CQuaternion a = CQuaternion::sNoRotation;
  CQuaternion b = CQuaternion::sNoRotation;
  mInput1->GetValue(ctx, frame, a);
  mInput2->GetValue(ctx, frame, b);
  out = CQuaternion::Multiply(a, b);
  return true;
}

bool CERotationAdd::GetConstValue(CQuaternion& out) const {
  CQuaternion a = CQuaternion::sNoRotation;
  CQuaternion b = CQuaternion::sNoRotation;
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  out = CQuaternion::Multiply(a, b);
  return true;
}

bool CERotationSub::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  CQuaternion a = CQuaternion::sNoRotation;
  CQuaternion b = CQuaternion::sNoRotation;
  mInput1->GetValue(ctx, frame, a);
  mInput2->GetValue(ctx, frame, b);
  out = CQuaternion::Multiply(a, Conjugate(b));
  return true;
}

bool CERotationSub::GetConstValue(CQuaternion& out) const {
  CQuaternion a = CQuaternion::sNoRotation;
  CQuaternion b = CQuaternion::sNoRotation;
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  out = CQuaternion::Multiply(a, Conjugate(b));
  return true;
}

bool CERotationNegAdd::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  CQuaternion a = CQuaternion::sNoRotation;
  CQuaternion b = CQuaternion::sNoRotation;
  mInput1->GetValue(ctx, frame, a);
  mInput2->GetValue(ctx, frame, b);
  out = CQuaternion::Multiply(Conjugate(a), b);
  return true;
}

bool CERotationNegAdd::GetConstValue(CQuaternion& out) const {
  CQuaternion a = CQuaternion::sNoRotation;
  CQuaternion b = CQuaternion::sNoRotation;
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  out = CQuaternion::Multiply(Conjugate(a), b);
  return true;
}

bool CERotationNegSub::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  CQuaternion a = CQuaternion::sNoRotation;
  CQuaternion b = CQuaternion::sNoRotation;
  mInput1->GetValue(ctx, frame, a);
  mInput2->GetValue(ctx, frame, b);
  out = CQuaternion::Multiply(Conjugate(a), Conjugate(b));
  return true;
}

bool CERotationNegSub::GetConstValue(CQuaternion& out) const {
  CQuaternion a = CQuaternion::sNoRotation;
  CQuaternion b = CQuaternion::sNoRotation;
  if (!mInput1->GetConstValue(a) || !mInput2->GetConstValue(b)) {
    return false;
  }
  out = CQuaternion::Multiply(Conjugate(a), Conjugate(b));
  return true;
}

bool CERotationEuler::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  float angles[3] = {0.f, 0.f, 0.f};
  mInput1->GetValue(ctx, frame, angles[0]);
  mInput2->GetValue(ctx, frame, angles[1]);
  mInput3->GetValue(ctx, frame, angles[2]);
  out = QuatGeneric(mOrder, angles[0] * skDegreesToRadians, angles[1] * skDegreesToRadians,
                    angles[2] * skDegreesToRadians);
  return true;
}

CQuaternion CERotationEuler::QuatGeneric(ERotationOrder order, float x, float y, float z) {
  static const uchar skXYZ[3] = {0, 1, 2};
  static const uchar skXZY[3] = {0, 2, 1};
  static const uchar skYXZ[3] = {1, 0, 2};
  static const uchar skYZX[3] = {1, 2, 0};
  static const uchar skZXY[3] = {2, 0, 1};
  static const uchar skZYX[3] = {2, 1, 0};
  const uchar* matrices = skZYX;
  switch (order) {
  case kRO_ZYX:
    return QuatZYX(x, y, z);
  case kRO_XYZ:
    matrices = skXYZ;
    break;
  case kRO_XZY:
    matrices = skXZY;
    break;
  case kRO_YXZ:
    matrices = skYXZ;
    break;
  case kRO_YZX:
    matrices = skYZX;
    break;
  case kRO_ZXY:
    matrices = skZXY;
    break;
  }
  const CMatrix3f rotX = CMatrix3f::RotateX(CRelAngle::FromRadians(x));
  const CMatrix3f rotY = CMatrix3f::RotateY(CRelAngle::FromRadians(y));
  const CMatrix3f rotZ = CMatrix3f::RotateZ(CRelAngle::FromRadians(z));
  const CMatrix3f* const all[3] = {&rotX, &rotY, &rotZ};
  return CQuaternion::FromMatrix(*all[matrices[0]] * *all[matrices[1]] * *all[matrices[2]]);
}

bool CERotationEuler::GetConstValue(CQuaternion& out) const {
  float angles[3];
  if (!mInput1->GetConstValue(angles[0]) || !mInput2->GetConstValue(angles[1]) ||
      !mInput3->GetConstValue(angles[2])) {
    return false;
  }
  out = QuatGeneric(mOrder, angles[0] * skDegreesToRadians, angles[1] * skDegreesToRadians,
                    angles[2] * skDegreesToRadians);
  return true;
}

bool CERotationEuler::ResolveInitialOnlyConflict() {
  return mInput1->GetIsInitialOnly() && mInput2->GetIsInitialOnly() && mInput3->GetIsInitialOnly();
}

CQuaternion CERotationEuler::QuatZYX(float xAngle, float yAngle, float zAngle) {
  SSinCos x(xAngle);
  SSinCos y(yAngle);
  SSinCos z(zAngle);
  x.Normalize();
  y.Normalize();
  z.Normalize();
  const float sxsy = x.mSin * y.mSin;
  const float cxsy = x.mCos * y.mSin;
  return CQuaternion::FromMatrix(CMatrix3f(
      y.mCos * z.mCos, sxsy * z.mCos - x.mCos * z.mSin, cxsy * z.mCos + x.mSin * z.mSin, //
      y.mCos * z.mSin, sxsy * z.mSin + x.mCos * z.mCos, cxsy * z.mSin - x.mSin * z.mCos, //
      -y.mSin, x.mSin * y.mCos, x.mCos * y.mCos));
}

bool CERotationEulerXYZ::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  float angles[3] = {0.f, 0.f, 0.f};
  mInput1->GetValue(ctx, frame, angles[0]);
  mInput2->GetValue(ctx, frame, angles[1]);
  mInput3->GetValue(ctx, frame, angles[2]);
  out = CParticleMath::CreateQuaternionFromEulerAnglesDeg_XYZ(
      *reinterpret_cast< const CVector3f* >(angles));
  return true;
}

bool CERotationEulerXYZ::GetConstValue(CQuaternion& out) const {
  float angles[3];
  if (!mInput1->GetConstValue(angles[0]) || !mInput2->GetConstValue(angles[1]) ||
      !mInput3->GetConstValue(angles[2])) {
    return false;
  }
  out = CParticleMath::CreateQuaternionFromEulerAnglesDeg_XYZ(
      *reinterpret_cast< const CVector3f* >(angles));
  return true;
}

bool CERotationEulerXYZ::ResolveInitialOnlyConflict() {
  return mInput1->GetIsInitialOnly() && mInput2->GetIsInitialOnly() && mInput3->GetIsInitialOnly();
}

bool CERotationConditional::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  bool condition = false;
  mInput1->GetValue(ctx, frame, condition);
  return (condition ? mInput3 : mInput2)->GetValue(ctx, frame, out);
}

bool CERotationConditional::GetConstValue(CQuaternion& out) const {
  bool condition = false;
  if (!mInput1->GetConstValue(condition)) {
    return false;
  }
  return (condition ? mInput3 : mInput2)->GetConstValue(out);
}

bool CERotationFromCamera::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  out = CQuaternion::FromMatrix(CParticleGen::GetCameraTransform(ctx));
  return true;
}

// An axis, and the two after it.
static const uchar skAxisOrder[3][3] = {{0, 1, 2}, {1, 2, 0}, {2, 0, 1}};

CERotationFromAxis::CERotationFromAxis(CElementTypeVector& a, CElementTypeVector& b,
                                       CElementTypeRotation& fallback, EAxisPair axes,
                                       ERotAxis normalized, ERotAxis rebuilt)
: IElement_Sub3(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationFromAxis, a, b, fallback)
, mRow1(skAxisOrder[axes][0] * 3)
, mRow2(skAxisOrder[axes][1] * 3)
, mRow3(skAxisOrder[axes][2] * 3)
, mNormalizedRow(skAxisOrder[normalized][0] * 3)
, mFrom1(skAxisOrder[rebuilt][1] * 3)
, mFrom2(skAxisOrder[rebuilt][2] * 3)
, mRebuiltRow(skAxisOrder[rebuilt][0] * 3)
, x37_(0) {}

static inline bool NormalizeRow(CMatrix3f& matrix, int row) {
  float* const v = reinterpret_cast< float* >(&matrix) + row;
  const float squared = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
  if (squared < CParticleValues::skMinNormalizableMagSqd) {
    return false;
  }
  const float scale = CMath::InvSqrtF(squared);
  v[0] = scale * v[0];
  v[1] = scale * v[1];
  v[2] = scale * v[2];
  return true;
}

bool CERotationFromAxis::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  CMatrix3f matrix;
  float* const rows = reinterpret_cast< float* >(&matrix);
  if (!mInput1->GetValue(ctx, frame, *reinterpret_cast< CVector3f* >(rows + mRow1)) ||
      !mInput2->GetValue(ctx, frame, *reinterpret_cast< CVector3f* >(rows + mRow2))) {
    return false;
  }
  if (NormalizeRow(matrix, mNormalizedRow) &&
      CParticleMath::CrossIntoMatrixRow(&matrix, mRow1, mRow2, mRow3) &&
      CParticleMath::CrossIntoMatrixRow(&matrix, mFrom1, mFrom2, mRebuiltRow)) {
    out = Conjugate(CQuaternion::FromMatrix(matrix));
    return true;
  }
  return mInput3->GetValue(ctx, frame, out);
}

bool CERotationFromAxis::GetConstValue(CQuaternion& out) const {
  CMatrix3f matrix;
  float* const rows = reinterpret_cast< float* >(&matrix);
  if (!mInput1->GetConstValue(*reinterpret_cast< CVector3f* >(rows + mRow1)) ||
      !mInput2->GetConstValue(*reinterpret_cast< CVector3f* >(rows + mRow2))) {
    return false;
  }
  if (NormalizeRow(matrix, mNormalizedRow) &&
      CParticleMath::CrossIntoMatrixRow(&matrix, mRow1, mRow2, mRow3) &&
      CParticleMath::CrossIntoMatrixRow(&matrix, mFrom1, mFrom2, mRebuiltRow)) {
    out = Conjugate(CQuaternion::FromMatrix(matrix));
    return true;
  }
  return mInput3->GetConstValue(out);
}

bool CERotationAdditionalValue::GetValue(const CVarContext& ctx, int frame,
                                         CQuaternion& out) const {
  return NElement::GetVar(ctx, mAddress, out);
}

bool CERotationParentAdditionalValue::GetValue(const CVarContext& ctx, int frame,
                                               CQuaternion& out) const {
  return NElement::GetParentVar(ctx, mAddress, mFallback, out);
}

bool CEBoneRotation::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  const IParticleChar* character = ctx.GetAnimContext();
  if (character == nullptr) {
    return false;
  }
  int bone;
  if (!mInput1->GetValue(ctx, frame, bone)) {
    return false;
  }
  return character->GetBoneRotation(&out, bone);
}

bool CERotationExternalValue::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  if (const CParticleExternalData* external = ctx.mSystem->mExternalData.get()) {
    out = *reinterpret_cast< const CQuaternion* >(&external->mVars[mIndex]);
    return true;
  }
  return mInput1->GetValue(ctx, frame, out);
}

bool CERotationProxyValue::GetValue(const CVarContext& ctx, int frame, CQuaternion& out) const {
  return mInput1->GetValue(ctx, frame, out);
}

// 90 degrees around Z.
static const CQuaternion skFromPrimeAxes(0.f, 0.f, 0.70710683f, 0.70710683f);
static const CQuaternion skToPrimeAxes(0.f, 0.f, 0.70710683f, 0.70710683f);

bool MPT_CERotationConvertToXLeftYUpZForward::GetValue(const CVarContext& ctx, int frame,
                                                       CQuaternion& out) const {
  CQuaternion a;
  if (!mInput1->GetValue(ctx, frame, a)) {
    return false;
  }
  out = CQuaternion::Multiply(CQuaternion::Multiply(skFromPrimeAxes, a), skToPrimeAxes);
  return true;
}

bool MPT_CERotationConvertToXLeftYUpZForward::GetConstValue(CQuaternion& out) const {
  CQuaternion a;
  if (!mInput1->GetConstValue(a)) {
    return false;
  }
  out = CQuaternion::Multiply(CQuaternion::Multiply(skFromPrimeAxes, a), skToPrimeAxes);
  return true;
}

bool MPT_CERotationConvertToXLeftYUpZForward::ResolveInitialOnlyConflict() {
  return mInput1->GetIsInitialOnly();
}

bool CERotationConst::GetConstValue(CQuaternion& out) const {
  out = mValue;
  return true;
}

CERotationSelection::CERotationSelection(CElementTypeInt& index, int count)
: CElementArray< CQuaternion >(NEvaluator::kVT_Rotation, NEvaluator::kET_ERotationSelection, index, count) {}
