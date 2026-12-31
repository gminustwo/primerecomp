#pragma once

#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/IImplicitSurface.hpp"

// A rectangle.
class CPlaneSurface : public IImplicitSurface {
public:
  CPlaneSurface(const CPlane& plane, const CVector3f& right, const CVector3f& up, const CVector3f& center, float width,
                float height);
  ~CPlaneSurface() override;
  CVector3f GetClosestPoint(const CVector3f& point) const override;
  CVector3f GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& offset) const override;
  bool IsFacing(const CVector3f& point) const override;
  CVector3f GetWorldSpacePoint(const CVector2f& at) const override;

private:
  CPlane mPlane;
  CVector3f mRight;
  CVector3f mUp;
  CVector3f mCenter;
  float mWidth;
  float mHeight;
};
CHECK_SIZEOF(CPlaneSurface, 0x48);
