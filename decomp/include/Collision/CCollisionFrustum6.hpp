#pragma once

#include "Kyoto/Math/CPlane.hpp"
#include "rstl/reserved_vector.hpp"

class CAABox;
class CSphere;

// Six planes around a shape or the path it takes, their normals point outward.
class CCollisionFrustum6 {
public:
  CCollisionFrustum6();

  static CCollisionFrustum6 FromSphere(const CSphere& sphere);
  static CCollisionFrustum6 FromAABox(const CAABox& box);
  static CCollisionFrustum6 FromSweptSphere(const CSphere& sphere, const CVector3f& sweep);
  static CCollisionFrustum6 FromSweptAABox(const CAABox& box, const CVector3f& sweep);

  const CPlane& FrustumPlaneFromIndex(int index) const;
  bool SphereTouches(const CSphere& sphere) const;
  bool BoxTouches(const CAABox& box) const;
  bool SphereOutside(const CSphere& sphere) const;
  bool BoxOutside(const CAABox& box) const;

private:
  rstl::reserved_vector< CPlane, 6 > mPlanes;
};
CHECK_SIZEOF(CCollisionFrustum6, 0x64);
