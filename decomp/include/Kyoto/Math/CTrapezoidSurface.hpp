#pragma once

#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/IImplicitSurface.hpp"

// A rectangle with another width at the top.
class CTrapezoidSurface : public IImplicitSurface {
public:
  CTrapezoidSurface(const CPlane& plane, const CVector3f& right, const CVector3f& up, const CVector3f& center,
                    float topWidth, float bottomWidth, float height);
  ~CTrapezoidSurface() override;
  CVector3f GetClosestPoint(const CVector3f& point) const override;
  CVector3f GetClosestPointWithNormalizedOffset(const CVector3f& point, const CVector2f& offset) const override;
  bool IsFacing(const CVector3f& point) const override;
  CVector3f GetWorldSpacePoint(const CVector2f& at) const override;

private:
  CPlane mPlane;
  CVector3f mRight;
  CVector3f mUp;
  CVector3f mCenter;
  float mTopWidth;
  float mBottomWidth;
  float mHeight;
};
CHECK_SIZEOF(CTrapezoidSurface, 0x48);
