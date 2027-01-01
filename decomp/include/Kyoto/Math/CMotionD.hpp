#pragma once

#include "Kyoto/Math/CQuaternionD.hpp"
#include "Kyoto/Math/CVector3d.hpp"
#include "types.h"

class CCoords;
class CCoordsD;
class CInputStream;
class CMotion;
class COutputStream;
class CTransform4d;

// CMotion in doubles.
class CMotionD {
public:
  CMotionD() = default;
  inline CMotionD(const CQuaternionD& rotation, const CVector3d& translation)
  : mRotation(rotation), mTranslation(translation) {}
  explicit CMotionD(const CCoords& coords);
  explicit CMotionD(const CCoordsD& coords);
  CMotionD(CInputStream& in);
  void PutTo(COutputStream& out) const;

  static CMotionD Convert(const CTransform4d& xf);
  static CMotionD Translate(const CVector3d& offset, const CMotionD& motion);
  static CMotionD x_y(const CMotionD& x, const CMotionD& y);
  static CMotionD x_y_ss(const CMotionD& x, const CMotionD& y);
  static CMotionD x_yinv(const CMotionD& x, const CMotionD& y);
  static CMotionD xinv_y_ss(const CMotionD& x, const CMotionD& y);
  static CMotionD xinv_y(const CMotionD& x, const CMotionD& y);
  static CMotionD x_yinv_ss(const CMotionD& x, const CMotionD& y);
  static CMotionD Slerp(const CMotionD& a, const CMotionD& b, double t);

  CMotion AsMotion() const;
  CCoordsD AsCoordsD() const;
  CTransform4d BuildTransform() const;
  CTransform4d BuildTransformInv() const;
  void PrecisionFix();
  CVector3d Transform(const CVector3d& v) const;

  inline const CQuaternionD& GetRotation() const { return mRotation; }
  inline const CVector3d& GetTranslation() const { return mTranslation; }

  static const CMotionD sIdentity;

private:
  CQuaternionD mRotation;
  CVector3d mTranslation;
};
CHECK_SIZEOF(CMotionD, 0x38);
