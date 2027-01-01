#pragma once

#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// A rotation and a translation.
class CCoordsNoScale {
public:
  inline CCoordsNoScale() {}
  inline CCoordsNoScale(const CQuaternion& rotation, const CVector3f& translation)
  : mRotation(rotation), mTranslation(translation) {}
  CCoordsNoScale(CInputStream& in);
  void PutTo(COutputStream& out) const;

  static CCoordsNoScale x_y(const CCoordsNoScale& x, const CCoordsNoScale& y);
  static CCoordsNoScale xinv_y_local(const CCoordsNoScale& x, const CCoordsNoScale& y);
  static CCoordsNoScale Slerp(const CCoordsNoScale& a, const CCoordsNoScale& b, float t);
  static void LoadFromStream(CCoordsNoScale* to, int count, CInputStream& in);

  static const CCoordsNoScale sIdentity;

  inline const CQuaternion& GetRotation() const { return mRotation; }
  inline const CVector3f& GetTranslation() const { return mTranslation; }
  inline CQuaternion& Rotation() { return mRotation; }
  inline CVector3f& Translation() { return mTranslation; }

private:
  CQuaternion mRotation;
  CVector3f mTranslation;
};
CHECK_SIZEOF(CCoordsNoScale, 0x1c);
