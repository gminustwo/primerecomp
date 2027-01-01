#include "Kyoto/Math/CEulerAnglesD.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3d.hpp"
#include "Kyoto/Math/CQuaternionD.hpp"
#include "Kyoto/Math/CTransform4d.hpp"
#include "libm.h"

// What an order means, all names are guesses: the three axes in the order the way to a matrix multiplies them, from the
// last to the first; whether that goes around the other way; and which angle belongs to which axis.
struct SRotationOrder {
  uchar mAxis0;
  uchar mAxis1;
  uchar mAxis2;
  uchar mOdd : 2;
  uchar mAngle0 : 2;
  uchar mAngle1 : 2;
  uchar mAngle2 : 2;
};

static const SRotationOrder skOrders[6] = {
    {0, 1, 2, 0, 0, 1, 2}, {2, 1, 0, 1, 2, 1, 0}, {1, 2, 0, 0, 1, 2, 0},
    {2, 0, 1, 0, 2, 0, 1}, {0, 2, 1, 1, 0, 2, 1}, {1, 0, 2, 1, 1, 0, 2},
};

static const double kMinCosine = 1.4210854715202004e-14; // 64 times the smallest step from 1
static const double kRadToDeg = 57.29577951308232;

static inline CEulerAnglesD Extract(const CMatrix3d& m, EEulerRotOrder order) {
  const SRotationOrder& axes = skOrders[order];
  const int i = axes.mAxis0;
  const int j = axes.mAxis1;
  const int k = axes.mAxis2;
  double angle0, angle1, angle2;
  const double cosine = CMath::SqrtD(m.Get(i, i) * m.Get(i, i) + m.Get(j, i) * m.Get(j, i));
  if (cosine > kMinCosine) {
    angle0 = atan2(m.Get(k, j), m.Get(k, k));
    angle1 = atan2(-m.Get(k, i), cosine);
    angle2 = atan2(m.Get(j, i), m.Get(i, i));
  } else {
    angle0 = atan2(-m.Get(j, k), m.Get(j, j));
    angle1 = atan2(-m.Get(k, i), cosine);
    angle2 = 0.0;
  }
  double angles[3] = {0.0, 0.0, 0.0};
  angles[axes.mAngle0] = angle0;
  angles[axes.mAngle1] = angle1;
  angles[axes.mAngle2] = angle2;
  if (axes.mOdd) {
    return CEulerAnglesD(-angles[0], -angles[1], -angles[2], order);
  }
  return CEulerAnglesD(angles[0], angles[1], angles[2], order);
}

CEulerAnglesD CEulerAnglesD::FromMatrix3d(const CMatrix3d& matrix, EEulerRotOrder order) {
  return Extract(matrix, order);
}

// The game's mistake: it reads the transform as if its rows had three numbers.
CEulerAnglesD CEulerAnglesD::FromTransform4d(const CTransform4d& xf, EEulerRotOrder order) {
  return Extract(reinterpret_cast< const CMatrix3d& >(xf), order);
}

static inline CMatrix3d BuildMatrix(double x, double y, double z, EEulerRotOrder order) {
  const SRotationOrder& axes = skOrders[order];
  const CMatrix3d rotationX = CMatrix3d::RotateX(x);
  const CMatrix3d rotationY = CMatrix3d::RotateY(y);
  const CMatrix3d rotationZ = CMatrix3d::RotateZ(z);
  const CMatrix3d* const rotations[3] = {&rotationX, &rotationY, &rotationZ};
  return *rotations[axes.mAxis2] * *rotations[axes.mAxis1] * *rotations[axes.mAxis0];
}

CMatrix3d CEulerAnglesD::ToMatrix3d() const { return BuildMatrix(mX, mY, mZ, mOrder); }

CEulerAnglesD CEulerAnglesD::FromQuaternionD(const CQuaternionD& rotation, EEulerRotOrder order) {
  return FromMatrix3d(rotation.BuildTransform(), order);
}

CQuaternionD CEulerAnglesD::ToQuaternionD() const {
  return CQuaternionD::FromMatrix(BuildMatrix(mX, mY, mZ, mOrder));
}

CTransform4d CEulerAnglesD::ToTransform4d(const CVector3d& translation) const {
  const CMatrix3d m = BuildMatrix(mX, mY, mZ, mOrder);
  return CTransform4d(m.Get(0, 0), m.Get(0, 1), m.Get(0, 2), translation.GetX(), //
                      m.Get(1, 0), m.Get(1, 1), m.Get(1, 2), translation.GetY(), //
                      m.Get(2, 0), m.Get(2, 1), m.Get(2, 2), translation.GetZ());
}

CVector3d CEulerAnglesD::GetRotationVectorAsRadians() const { return CVector3d(mX, mY, mZ); }

CVector3d CEulerAnglesD::GetRotationVectorAsDegrees() const {
  return CVector3d(mX * kRadToDeg, mY * kRadToDeg, mZ * kRadToDeg);
}
