#pragma once

#include "Kyoto/Math/CUnitVector3f.hpp"

class CAABox;
class COBBox;
class CPlane;
class CTransform4f;

// A cylinder with round ends: every point within the radius of the segment from A to B.
class CCapsule {
public:
  CCapsule(const CVector3f& a, const CVector3f& b, float radius);
  CCapsule(CInputStream& in);
  void PutTo(COutputStream& out) const;

  CCapsule GetTransformedCapsule(const CTransform4f& xf) const;
  CCapsule GetTranslatedCapsule(const CVector3f& offset) const;
  CAABox CalculateAABox() const;
  CAABox CalculateAABox(const CTransform4f& xf) const;
  COBBox CalculateOBBox() const;
  CVector3f ClampToSurface(const CVector3f& point) const;
  CUnitVector3f GetSurfaceNormal(const CVector3f& point) const;
  bool PointInside(const CVector3f& point) const;
  CVector3f GetCenter() const;
  // Negative behind the plane, 0 when the capsule touches it.
  float ClosestDistanceToPlane(const CPlane& plane) const;
  CVector3f ClosestPointToPlane(const CPlane& plane) const;

  const CVector3f& GetPointA() const { return mPointA; }
  const CVector3f& GetPointB() const { return mPointB; }
  float GetRadius() const { return mRadius; }
  inline void SetRadius(float radius) { mRadius = radius; } // the name is a guess

private:
  CVector3f mPointA;
  CVector3f mPointB;
  float mRadius;
};
CHECK_SIZEOF(CCapsule, 0x1c);
