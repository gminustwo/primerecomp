#pragma once

#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

class CAABox;
class CTransform4f;

class CSphere {
public:
  inline CSphere(const CVector3f& center, float radius) : mCenter(center), mRadius(radius) {}
  inline CSphere(CInputStream& in) : mCenter(in), mRadius(in.ReadReal32()) {}

  CUnitVector3f GetSurfaceNormal(const CVector3f& point) const;
  // On the surface, also for a point inside.
  CVector3f GetClosestPoint(const CVector3f& point) const;
  // Only points outside move to the surface.
  CVector3f ClampToSurface(const CVector3f& point) const;
  CAABox CalculateAABox() const;
  CAABox CalculateAABox(const CTransform4f& xf) const;

  const CVector3f& GetCenter() const { return mCenter; }
  float GetRadius() const { return mRadius; }
  // The game inlines these; the names are guesses.
  inline void SetCenter(const CVector3f& center) { mCenter = center; }
  inline void SetRadius(float radius) { mRadius = radius; }

private:
  CVector3f mCenter;
  float mRadius;
};
CHECK_SIZEOF(CSphere, 0x10);
