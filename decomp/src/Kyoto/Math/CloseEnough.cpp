#include "Kyoto/Math/CloseEnough.hpp"

#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CQuaternionD.hpp"
#include "Kyoto/Math/CScale3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3d.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CVector4i.hpp"

bool close_enough(const CVector3f& a, const CVector3f& b, float epsilon) {
  return __builtin_fabsf(a.GetX() - b.GetX()) < epsilon &&
         __builtin_fabsf(a.GetY() - b.GetY()) < epsilon &&
         __builtin_fabsf(a.GetZ() - b.GetZ()) < epsilon;
}

bool close_enough(const CVector3d& a, const CVector3d& b, double epsilon) {
  return __builtin_fabs(a.GetX() - b.GetX()) < epsilon &&
         __builtin_fabs(a.GetY() - b.GetY()) < epsilon &&
         __builtin_fabs(a.GetZ() - b.GetZ()) < epsilon;
}

bool close_enough(const CVector4f& a, const CVector4f& b, float epsilon) {
  return __builtin_fabsf(a.GetX() - b.GetX()) < epsilon &&
         __builtin_fabsf(a.GetY() - b.GetY()) < epsilon &&
         __builtin_fabsf(a.GetZ() - b.GetZ()) < epsilon &&
         __builtin_fabsf(a.GetW() - b.GetW()) < epsilon;
}

bool close_enough(const CVector2f& a, const CVector2f& b, float epsilon) {
  return __builtin_fabsf(a.GetX() - b.GetX()) < epsilon &&
         __builtin_fabsf(a.GetY() - b.GetY()) < epsilon;
}

bool close_enough(const CQuaternion& a, const CQuaternion& b, float epsilon) {
  return __builtin_fabsf(a.AxisX() - b.AxisX()) < epsilon &&
         __builtin_fabsf(a.AxisY() - b.AxisY()) < epsilon &&
         __builtin_fabsf(a.AxisZ() - b.AxisZ()) < epsilon &&
         __builtin_fabsf(a.GetScalar() - b.GetScalar()) < epsilon;
}

bool operator==(const CQuaternion& a, const CQuaternion& b) {
  return a.AxisX() == b.AxisX() && a.AxisY() == b.AxisY() && a.AxisZ() == b.AxisZ() &&
         a.GetScalar() == b.GetScalar();
}

bool close_enough(const CQuaternionD& a, const CQuaternionD& b, double epsilon) {
  const double dot = a.GetScalar() * b.GetScalar() +
                     CVector3d::Dot(CVector3d(a.AxisX(), a.AxisY(), a.AxisZ()), CVector3d(b.AxisX(), b.AxisY(), b.AxisZ()));
  if (!(dot >= 0.0)) {
    return close_enough(a, -b, epsilon);
  }
  return __builtin_fabs(a.AxisX() - b.AxisX()) < epsilon &&
         __builtin_fabs(a.AxisY() - b.AxisY()) < epsilon &&
         __builtin_fabs(a.AxisZ() - b.AxisZ()) < epsilon &&
         __builtin_fabs(a.GetScalar() - b.GetScalar()) < epsilon;
}

bool close_enough(const CMatrix3f& a, const CMatrix3f& b, float epsilon) {
  return __builtin_fabsf(a.Get(0, 0) - b.Get(0, 0)) < epsilon &&
         __builtin_fabsf(a.Get(0, 1) - b.Get(0, 1)) < epsilon &&
         __builtin_fabsf(a.Get(0, 2) - b.Get(0, 2)) < epsilon &&
         __builtin_fabsf(a.Get(1, 0) - b.Get(1, 0)) < epsilon &&
         __builtin_fabsf(a.Get(1, 1) - b.Get(1, 1)) < epsilon &&
         __builtin_fabsf(a.Get(1, 2) - b.Get(1, 2)) < epsilon &&
         __builtin_fabsf(a.Get(2, 0) - b.Get(2, 0)) < epsilon &&
         __builtin_fabsf(a.Get(2, 1) - b.Get(2, 1)) < epsilon &&
         __builtin_fabsf(a.Get(2, 2) - b.Get(2, 2)) < epsilon;
}

bool close_enough(const CMatrix4f& a, const CMatrix4f& b, float epsilon) {
  return __builtin_fabsf(a.Get(0, 0) - b.Get(0, 0)) < epsilon &&
         __builtin_fabsf(a.Get(0, 1) - b.Get(0, 1)) < epsilon &&
         __builtin_fabsf(a.Get(0, 2) - b.Get(0, 2)) < epsilon &&
         __builtin_fabsf(a.Get(0, 3) - b.Get(0, 3)) < epsilon &&
         __builtin_fabsf(a.Get(1, 0) - b.Get(1, 0)) < epsilon &&
         __builtin_fabsf(a.Get(1, 1) - b.Get(1, 1)) < epsilon &&
         __builtin_fabsf(a.Get(1, 2) - b.Get(1, 2)) < epsilon &&
         __builtin_fabsf(a.Get(1, 3) - b.Get(1, 3)) < epsilon &&
         __builtin_fabsf(a.Get(2, 0) - b.Get(2, 0)) < epsilon &&
         __builtin_fabsf(a.Get(2, 1) - b.Get(2, 1)) < epsilon &&
         __builtin_fabsf(a.Get(2, 2) - b.Get(2, 2)) < epsilon &&
         __builtin_fabsf(a.Get(2, 3) - b.Get(2, 3)) < epsilon &&
         __builtin_fabsf(a.Get(3, 0) - b.Get(3, 0)) < epsilon &&
         __builtin_fabsf(a.Get(3, 1) - b.Get(3, 1)) < epsilon &&
         __builtin_fabsf(a.Get(3, 2) - b.Get(3, 2)) < epsilon &&
         __builtin_fabsf(a.Get(3, 3) - b.Get(3, 3)) < epsilon;
}

bool close_enough(const CTransform4f& a, const CTransform4f& b, float epsilon) {
  return __builtin_fabsf(a.Get(0, 0) - b.Get(0, 0)) < epsilon &&
         __builtin_fabsf(a.Get(0, 1) - b.Get(0, 1)) < epsilon &&
         __builtin_fabsf(a.Get(0, 2) - b.Get(0, 2)) < epsilon &&
         __builtin_fabsf(a.Get(0, 3) - b.Get(0, 3)) < epsilon &&
         __builtin_fabsf(a.Get(1, 0) - b.Get(1, 0)) < epsilon &&
         __builtin_fabsf(a.Get(1, 1) - b.Get(1, 1)) < epsilon &&
         __builtin_fabsf(a.Get(1, 2) - b.Get(1, 2)) < epsilon &&
         __builtin_fabsf(a.Get(1, 3) - b.Get(1, 3)) < epsilon &&
         __builtin_fabsf(a.Get(2, 0) - b.Get(2, 0)) < epsilon &&
         __builtin_fabsf(a.Get(2, 1) - b.Get(2, 1)) < epsilon &&
         __builtin_fabsf(a.Get(2, 2) - b.Get(2, 2)) < epsilon &&
         __builtin_fabsf(a.Get(2, 3) - b.Get(2, 3)) < epsilon;
}

bool close_enough(const CVector4i& a, const CVector4i& b, int) {
  return a.GetX() == b.GetX() && a.GetY() == b.GetY() && a.GetZ() == b.GetZ() && a.GetW() == b.GetW();
}

bool close_enough(const CScale3f& a, const CScale3f& b, float epsilon) {
  return __builtin_fabsf(a.GetX() - b.GetX()) < epsilon &&
         __builtin_fabsf(a.GetY() - b.GetY()) < epsilon &&
         __builtin_fabsf(a.GetZ() - b.GetZ()) < epsilon;
}
