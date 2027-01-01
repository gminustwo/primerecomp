#pragma once

#include "Kyoto/Math/CVector3d.hpp"
#include "types.h"

class CMatrix3d;
class CQuaternionD;
class CTransform4d;

// Which axis is turned first. Only the one that is used has a value; its name is a guess.
enum EEulerRotOrder : signed char { kERO_ZYX = 5 };

// Three angles in radians and their order.
class CEulerAnglesD {
public:
  CEulerAnglesD() = default;
  inline CEulerAnglesD(double x, double y, double z, EEulerRotOrder order)
  : mX(x), mY(y), mZ(z), mOrder(order) {}

  static CEulerAnglesD FromMatrix3d(const CMatrix3d& matrix, EEulerRotOrder order);
  static CEulerAnglesD FromTransform4d(const CTransform4d& xf, EEulerRotOrder order);
  static CEulerAnglesD FromQuaternionD(const CQuaternionD& rotation, EEulerRotOrder order);

  CMatrix3d ToMatrix3d() const;
  CQuaternionD ToQuaternionD() const;
  CTransform4d ToTransform4d(const CVector3d& translation) const;
  CVector3d GetRotationVectorAsRadians() const;
  CVector3d GetRotationVectorAsDegrees() const;

private:
  double mX;
  double mY;
  double mZ;
  EEulerRotOrder mOrder;
};
CHECK_SIZEOF(CEulerAnglesD, 0x20);
