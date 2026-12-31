#pragma once

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3d.hpp"
#include "types.h"

class CInputStream;
class CMatrix3d;
class COutputStream;
class CQuaternion;
class CTransform4d;

// CQuaternion in doubles. Four numbers are brought to length 1 on the way in.
class CQuaternionD {
public:
  CQuaternionD() = default;
  inline CQuaternionD(double w, double x, double y, double z) {
    const double scale = 1.0 / CMath::SqrtD(w * w + x * x + y * y + z * z);
    mW = w * scale;
    mImaginary = CVector3d(x * scale, y * scale, z * scale);
  }
  CQuaternionD(CInputStream& in);
  CQuaternionD(const CQuaternion& quat);
  void PutTo(COutputStream& out) const;

  static CQuaternionD FromMatrix(const CMatrix3d& matrix);
  static void Slerp(CQuaternionD& out, const CQuaternionD& a, const CQuaternionD& b, double t);
  static void Lerp(CQuaternionD& out, const CQuaternionD& a, const CQuaternionD& b, double t);
  static void LerpLocal(CQuaternionD& out, const CQuaternionD& a, const CQuaternionD& b, double t);

  // A guess: the game has the numbers in its instructions.
  static inline CQuaternionD NoRotation() {
    return CQuaternionD(SAsIs(), 1.0, CVector3d(0.0, 0.0, 0.0));
  }

  void Normalize();
  CQuaternionD AsNormalized() const;
  // Drops the parts that are too small to show next to the others.
  CQuaternionD PrecisionFix() const;
  CMatrix3d BuildTransform() const;
  void BuildTransform4d(CTransform4d* out, const CVector3d& translation) const;
  CQuaternionD operator*(const CQuaternionD& other) const;
  CVector3d Transform(const CVector3d& v) const;
  CQuaternion AsQuaternion() const;
  CVector3d GetLeftVector() const;
  CVector3d GetUpVector() const;
  CVector3d GetForwardVector() const;
  // The rotation back, if the length is 1. The game inlines it; the name is a guess.
  inline CQuaternionD Conjugate() const {
    return CQuaternionD(SAsIs(), mW, CVector3d(-AxisX(), -AxisY(), -AxisZ()));
  }

  // The same turn; the game inlines it.
  inline CQuaternionD operator-() const {
    return CQuaternionD(SAsIs(), -mW, CVector3d(-AxisX(), -AxisY(), -AxisZ()));
  }

  double GetScalar() const { return mW; }
  const CVector3d& GetVector() const { return mImaginary; }
  double AxisX() const { return mImaginary.GetX(); }
  double AxisY() const { return mImaginary.GetY(); }
  double AxisZ() const { return mImaginary.GetZ(); }

private:
  struct SAsIs {};
  inline CQuaternionD(SAsIs, double w, const CVector3d& imaginary)
  : mW(w), mImaginary(imaginary) {}
  inline double GetScaleToUnit() const {
    return 1.0 / CMath::SqrtD(mW * mW + mImaginary.MagSquared());
  }

  double mW;
  CVector3d mImaginary;
};
CHECK_SIZEOF(CQuaternionD, 0x20);
