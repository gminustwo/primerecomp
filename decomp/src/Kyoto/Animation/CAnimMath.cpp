#include "Kyoto/Animation/CAnimMath.hpp"

#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3d.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CQuaternionD.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3d.hpp"
#include "Kyoto/Math/CVector3f.hpp"

double CAnimMath::CalcVecErrorD(const CVector3d& a, const CVector3d& b) { return (a - b).Magnitude(); }

float CAnimMath::CalcVecError(const CVector3f& a, const CVector3f& b) { return (a - b).Magnitude(); }

double CAnimMath::CalcRotErrorD_Vec(const CMatrix3d& a, const CMatrix3d& b) {
  const CVector3d left = a.GetColumn(0) - b.GetColumn(0);
  const CVector3d up = a.GetColumn(1) - b.GetColumn(1);
  const CVector3d forward = a.GetColumn(2) - b.GetColumn(2);
  return left.Magnitude() * 0.28125 + up.Magnitude() * 0.28125 + forward.Magnitude() * 0.28125;
}

double CAnimMath::CalcRotErrorD_Vec(const CQuaternionD& a, const CQuaternionD& b) {
  return CalcRotErrorD_Vec(a.BuildTransform(), b.BuildTransform());
}

float CAnimMath::CalcRotError_Vec(const CQuaternion& a, const CQuaternion& b) {
  const CMatrix3f matrixA = a.BuildTransform();
  const CMatrix3f matrixB = b.BuildTransform();
  const CVector3f left = matrixA.GetColumn(0) - matrixB.GetColumn(0);
  const CVector3f up = matrixA.GetColumn(1) - matrixB.GetColumn(1);
  const CVector3f forward = matrixA.GetColumn(2) - matrixB.GetColumn(2);
  return left.Magnitude() * 0.28125f + up.Magnitude() * 0.28125f + forward.Magnitude() * 0.28125f;
}

float CAnimMath::CalcTransformError_Vec(const CTransform4f& a, const CTransform4f& b) {
  const CVector3f left = a.GetColumn(0) - b.GetColumn(0);
  const CVector3f up = a.GetColumn(1) - b.GetColumn(1);
  const CVector3f forward = a.GetColumn(2) - b.GetColumn(2);
  return left.Magnitude() * 0.28125f + up.Magnitude() * 0.28125f + forward.Magnitude() * 0.28125f;
}

bool CAnimMath::BuildRelTransformNoScalePropagation(CCoords& out, const CTransform4f& parent,
                                                    const CVector3f& parentScale, const CTransform4f& abs) {
  if (!parent.IsInvertible()) {
    return false;
  }
  const CTransform4f toParent = parent.GetInverse();
  const CVector3f translation = toParent * abs.GetColumn(3);
  CMatrix3f matrix = toParent.BuildMatrix3f() * abs.BuildMatrix3f();
  const float x = parentScale.GetX();
  const float y = parentScale.GetY();
  const float z = parentScale.GetZ();
  matrix = CMatrix3f(x * matrix.Get(0, 0), x * matrix.Get(0, 1), x * matrix.Get(0, 2), //
                     y * matrix.Get(1, 0), y * matrix.Get(1, 1), y * matrix.Get(1, 2), //
                     z * matrix.Get(2, 0), z * matrix.Get(2, 1), z * matrix.Get(2, 2));
  CMatrix3f rotation;
  CVector3f scale;
  CMatrix3f::ExtractScale(matrix, &rotation, &scale);
  out = CCoords(CQuaternion::FromMatrix(rotation), scale, translation);
  out.mRotation.BuildTransform(); // never used, perhaps for a check that isn't there anymore
  return true;
}

bool CAnimMath::ShortestArc_SafePreNorm(CQuaternion& out, const CVector3f& from, const CVector3f& to) {
  const float dot = from.GetX() * to.GetX() + from.GetY() * to.GetY() + from.GetZ() * to.GetZ();
  if (dot >= 0.9999985f) {
    out = CQuaternion::sNoRotation;
    return true;
  }
  const float s = CMath::SqrtF((dot + 1.f) * 2.f);
  const float inverse = 1.f / s;
  float w = s * 0.5f;
  float x = inverse * (from.GetY() * to.GetZ() - from.GetZ() * to.GetY());
  float y = inverse * (from.GetZ() * to.GetX() - from.GetX() * to.GetZ());
  float z = inverse * (from.GetX() * to.GetY() - from.GetY() * to.GetX());
  if (dot <= -0.99951172f) {
    if (dot <= -0.99999976f) {
      return false;
    }
    // Nearly opposite: what is left of the length is lost in rounding.
    const float unit = float(CMath::InvSqrtD(double(w) * double(w) + double(x) * double(x) + double(y) * double(y) +
                                             double(z) * double(z)));
    w *= unit;
    x *= unit;
    y *= unit;
    z *= unit;
  }
  out = CQuaternion(w, x, y, z);
  return true;
}
