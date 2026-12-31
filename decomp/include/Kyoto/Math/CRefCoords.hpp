#pragma once

#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// Coordinates that are somewhere else. The names of the members are guesses.
class CRefCoords {
public:
  inline CRefCoords(const CQuaternion& rotation, const CVector3f& scale, const CVector3f& translation)
  : mRotation(rotation), mScale(scale), mTranslation(translation) {}

  inline CVector3f Transform(const CVector3f& v) const {
    return mTranslation + mRotation.TransformLocal(CVector3f::ByElementMultiply(mScale, v));
  }

  const CQuaternion& mRotation;
  const CVector3f& mScale;
  const CVector3f& mTranslation;
};
CHECK_SIZEOF(CRefCoords, 0x18);
