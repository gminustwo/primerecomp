#pragma once

#include "Kyoto/Math/CCylinder.hpp"
#include "Kyoto/Math/IImplicitSurface.hpp"

// A cylinder's side, the axis's point in the middle.
class CCylinderSurface : public IImplicitSurface {
public:
  CCylinderSurface(const CCylinder& cylinder, float length, const CUnitVector3f& reference);
  ~CCylinderSurface() override;
  CVector3f GetClosestPoint(const CVector3f& point) const override;
  CVector3f GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& offset) const override;
  bool IsFacing(const CVector3f& point) const override;
  CVector3f GetWorldSpacePoint(const CVector2f& at) const override;

private:
  CCylinder mCylinder;
  float mLength;
  CUnitVector3f mReference; // where a turn starts
};
CHECK_SIZEOF(CCylinderSurface, 0x38);
