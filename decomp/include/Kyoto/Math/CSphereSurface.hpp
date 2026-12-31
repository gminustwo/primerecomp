#pragma once

#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/IImplicitSurface.hpp"

class CSphereSurface : public IImplicitSurface {
public:
  CSphereSurface(const CSphere& sphere);
  ~CSphereSurface() override;
  CVector3f GetClosestPoint(const CVector3f& point) const override;
  CVector3f GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& offset) const override;
  bool IsFacing(const CVector3f& point) const override;
  CVector3f GetWorldSpacePoint(const CVector2f& at) const override;

private:
  CSphere mSphere;
};
CHECK_SIZEOF(CSphereSurface, 0x18);
