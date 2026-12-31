#include "Kyoto/Math/CAxisAngle.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3d.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3d.hpp"
#include "libm.h"

const float CAxisAngle::skEpsilon = 0.005f;

static const float kMinMagnitude = 1e-5f;
static const float kPrecision = 0.0001220703125f;
static const double kMinRotation = 1e-7;
static const double kMinMagSquared = 1e-10f;

static inline CAxisAngle QuaternionToAxisAngle(const CQuaternion& quat) {
  double halfAngle = acos(quat.GetScalar());
  float magnitude = quat.GetVector().Magnitude();
  if (__builtin_fabsf(magnitude) < kMinMagnitude) {
    return CAxisAngle(CVector3f::skZeroVector);
  }
  return CAxisAngle(quat.GetVector() * (float(halfAngle * 2.0) / magnitude));
}

CAxisAngle CAxisAngle::FromMatrix3f(const CMatrix3f& matrix) {
  return QuaternionToAxisAngle(CQuaternion::FromMatrix(matrix));
}

CAxisAngle CAxisAngle::FromQuaternion(const CQuaternion& quat) {
  return QuaternionToAxisAngle(quat);
}

CAxisAngle CAxisAngle::FromMatrix3d(const CMatrix3d& matrix) {
  double cosAngle = (matrix.Get(0, 0) + matrix.Get(1, 1) + matrix.Get(2, 2) - 1.0) * 0.5;
  // Beyond 1 counts as no rotation; a NaN goes on.
  if (cosAngle > 1.0 || __builtin_fabs(cosAngle - 1.0) < kMinRotation) {
    return CAxisAngle(CVector3f::skZeroVector);
  }

  double angle = acos(cosAngle);
  double x = matrix.Get(2, 1) - matrix.Get(1, 2);
  double y = matrix.Get(0, 2) - matrix.Get(2, 0);
  double z = matrix.Get(1, 0) - matrix.Get(0, 1);
  double scale = angle * CMath::InvSqrtD(x * x + y * y + z * z);
  return CAxisAngle(CVector3f(float(scale * x), float(scale * y), float(scale * z)));
}

CAxisAngle CAxisAngle::FromTransform4f(const CTransform4f& xf) {
  // As the game does it: each row as a vector.
  const CVector3f& row0 = *reinterpret_cast< const CVector3f* >(xf.GetRowPtr(0));
  const CVector3f& row1 = *reinterpret_cast< const CVector3f* >(xf.GetRowPtr(1));
  const CVector3f& row2 = *reinterpret_cast< const CVector3f* >(xf.GetRowPtr(2));
  return QuaternionToAxisAngle(CQuaternion::FromMatrix(CMatrix3f(row0, row1, row2)));
}

CMatrix3f CAxisAngle::ToMatrix3f(const CAxisAngle& axisAngle) {
  return ToQuaternion(axisAngle).BuildTransform();
}

CQuaternion CAxisAngle::ToQuaternion(const CAxisAngle& axisAngle) {
  if (!axisAngle.IsNormalizable()) {
    return CQuaternion::sNoRotation;
  }
  return CQuaternion::AxisAngle(CUnitVector3f(axisAngle.AsNormalized()),
                                CRelAngle::FromRadians(axisAngle.Magnitude()));
}

CMatrix3d CAxisAngle::ToMatrix3d(const CAxisAngle& axisAngle) {
  CVector3d axis(axisAngle);
  if (__builtin_fabs(axis.MagSquared()) < kMinMagSquared) {
    return CMatrix3d::sIdentity;
  }

  double angle = axis.Magnitude();
  axis /= angle;
  double c = cos(angle);
  double s = sin(angle);
  double t = 1.0 - c;
  double x = axis.GetX();
  double y = axis.GetY();
  double z = axis.GetZ();
  return CMatrix3d(c + t * (x * x), t * (x * y) - s * z, s * y + t * (x * z), //
                   t * (x * y) + s * z, c + t * (y * y), t * (y * z) - s * x, //
                   t * (x * z) - s * y, s * x + t * (y * z), c + t * (z * z));
}

CTransform4f CAxisAngle::ToTransform4f(const CAxisAngle& axisAngle) {
  return ToQuaternion(axisAngle).BuildTransform4f();
}

void CAxisAngle::PrecisionFix() {
  if (__builtin_fabsf(GetX()) < kPrecision) {
    SetX(0.f);
  }
  if (__builtin_fabsf(GetY()) < kPrecision) {
    SetY(0.f);
  }
  if (__builtin_fabsf(GetZ()) < kPrecision) {
    SetZ(0.f);
  }
}

bool close_enough(const CAxisAngle& a, const CAxisAngle& b, float epsilon) {
  return __builtin_fabsf(a.GetX() - b.GetX()) < epsilon &&
         __builtin_fabsf(a.GetY() - b.GetY()) < epsilon &&
         __builtin_fabsf(a.GetZ() - b.GetZ()) < epsilon;
}

bool small_enough(const CAxisAngle& v, float epsilon) {
  return __builtin_fabsf(v.GetX() - CVector3f::skZeroVector.GetX()) < epsilon &&
         __builtin_fabsf(v.GetY() - CVector3f::skZeroVector.GetY()) < epsilon &&
         __builtin_fabsf(v.GetZ() - CVector3f::skZeroVector.GetZ()) < epsilon;
}

void CAxisAngle::PutTo(COutputStream& out) const { CVector3f::PutTo(out); }
