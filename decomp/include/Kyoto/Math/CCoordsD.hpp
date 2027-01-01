#pragma once

#include "Kyoto/Math/CQuaternionD.hpp"
#include "Kyoto/Math/CVector3d.hpp"
#include "types.h"

// CCoords in doubles. Only the layout is known.
class CCoordsD {
public:
  CCoordsD() = default;
  inline CCoordsD(const CQuaternionD& rotation, const CVector3d& scale, const CVector3d& translation)
  : mRotation(rotation), mScale(scale), mTranslation(translation) {}

  inline const CQuaternionD& GetRotation() const { return mRotation; }
  inline const CVector3d& GetScale() const { return mScale; }
  inline const CVector3d& GetTranslation() const { return mTranslation; }

private:
  CQuaternionD mRotation;
  CVector3d mScale;
  CVector3d mTranslation;
};
CHECK_SIZEOF(CCoordsD, 0x50);
