#pragma once

#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CInputStream;
class COutputStream;
class CTransform4f;

// A place with a rotation and a scale. In the functions x and y are such places, x's applied last.
class CCoords {
public:
  CCoords() = default;
  constexpr CCoords(const CQuaternion& rotation, const CVector3f& scale,
                    const CVector3f& translation)
  : mRotation(rotation), mScale(scale), mTranslation(translation) {}
  CCoords(CInputStream& in);
  void PutTo(COutputStream& out) const;

  static void x_y_ss(CCoords* out, const CCoords& x, const CCoords& y);
  static CCoords x_y_noscale(const CCoords& x, const CCoords& y);
  static CCoords x_y(const CCoords& x, const CCoords& y);
  static void x_yinv_ss(CCoords* out, const CCoords& x, const CCoords& y);
  static void xinv_y(CCoords* out, const CCoords& x, const CCoords& y);
  static CCoords xinv_y_noscale_local(const CCoords& x, const CCoords& y);
  static CTransform4f x_y_as_transform(const CCoords& x, const CCoords& y);
  static void Slerp(CCoords* out, const CCoords& a, const CCoords& b, float t);
  static CCoords Convert(const CTransform4f& xf);
  static void TranslationInv(CVector3f* out, const CCoords& coords);

  CTransform4f BuildTransform() const;
  CTransform4f operator*(const CTransform4f& xf) const;
  CVector3f Transform(const CVector3f& v) const;
  CVector3f TransformVelocity(const CVector3f& v) const;

  inline const CQuaternion& GetRotation() const { return mRotation; }
  inline const CVector3f& GetScale() const { return mScale; }
  inline const CVector3f& GetTranslation() const { return mTranslation; }
  inline bool IsScaledEvenly() const { // guess
    return mScale.GetX() == mScale.GetY() && mScale.GetY() == mScale.GetZ();
  }

  static const CCoords sIdentity;

  CQuaternion mRotation;
  CVector3f mScale;
  CVector3f mTranslation;
};
CHECK_SIZEOF(CCoords, 0x28);
