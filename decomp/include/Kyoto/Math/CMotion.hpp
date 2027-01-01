#pragma once

#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CCoords;
class CInputStream;
class COutputStream;
class CTransform4f;

// A place with a rotation, without a scale. In the functions x and y are such places, x's applied last; those that end in
// "ss" leave the offsets as they are and only add or subtract them.
class CMotion {
public:
  CMotion() = default;
  constexpr CMotion(const CQuaternion& rotation, const CVector3f& translation)
  : mRotation(rotation), mTranslation(translation) {}
  explicit CMotion(const CCoords& coords);
  CMotion(CInputStream& in);
  void PutTo(COutputStream& out) const;

  static CMotion Convert(const CTransform4f& xf);
  static CMotion Translate(const CVector3f& offset, const CMotion& motion);
  static CMotion x_y(const CMotion& x, const CMotion& y);
  static CMotion x_y_ss(const CMotion& x, const CMotion& y);
  static CMotion x_yinv(const CMotion& x, const CMotion& y);
  static CMotion xinv_y_ss(const CMotion& x, const CMotion& y);
  static CMotion xinv_y(const CMotion& x, const CMotion& y);
  static CMotion x_yinv_ss(const CMotion& x, const CMotion& y);
  static CMotion Slerp(const CMotion& a, const CMotion& b, float t);

  CCoords AsCoords() const;
  CTransform4f BuildTransform() const;
  CTransform4f BuildTransformInv() const;
  CVector3f Transform(const CVector3f& v) const;

  inline const CQuaternion& GetRotation() const { return mRotation; }
  inline const CVector3f& GetTranslation() const { return mTranslation; }

private:
  CQuaternion mRotation;
  CVector3f mTranslation;
};
CHECK_SIZEOF(CMotion, 0x1c);
