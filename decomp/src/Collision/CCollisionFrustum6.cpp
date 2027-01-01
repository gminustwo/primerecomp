#include "Collision/CCollisionFrustum6.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CloseEnough.hpp"

CCollisionFrustum6::CCollisionFrustum6() {}

// The names of the static functions are guesses.
static inline CPlane PlaneOnSphere(const CUnitVector3f& normal, const CVector3f& center, float radius) {
  return CPlane(normal, CVector3f::Dot(normal, center + normal * radius));
}

static inline CPlane PlaneOnBox(const CUnitVector3f& normal, const CAABox& box) {
  return CPlane(normal, CVector3f::Dot(normal, box.FurthestPointAlongVector(normal)));
}

// Two directions at right angles to a path and each other.
static inline void MakeSides(const CVector3f& direction, CVector3f& side, CVector3f& top) {
  const CVector3f up(0.f, 1.f, 0.f);
  const CVector3f right(1.f, 0.f, 0.f);
  side = CVector3f::Cross(up, direction);
  if (close_enough(direction, up, 0.0001f) || !side.IsNormalizable()) {
    side = right;
  } else {
    side.Normalize();
  }
  top = CVector3f::Cross(direction, side);
  if (top.IsNormalizable()) {
    top.Normalize();
  }
}

static inline CUnitVector3f AsUnit(const CVector3f& v) { return CUnitVector3f(v.GetX(), v.GetY(), v.GetZ()); }

CCollisionFrustum6 CCollisionFrustum6::FromSphere(const CSphere& sphere) {
  const CVector3f& center = sphere.GetCenter();
  const float radius = sphere.GetRadius();
  CCollisionFrustum6 frustum;
  frustum.mPlanes.push_back(CPlane(CUnitVector3f(0.f, 1.f, 0.f), radius + center.GetY()));
  frustum.mPlanes.push_back(CPlane(CUnitVector3f(0.f, -1.f, 0.f), -(center.GetY() - radius)));
  frustum.mPlanes.push_back(CPlane(CUnitVector3f(1.f, 0.f, 0.f), radius + center.GetX()));
  frustum.mPlanes.push_back(CPlane(CUnitVector3f(-1.f, 0.f, 0.f), -(center.GetX() - radius)));
  frustum.mPlanes.push_back(CPlane(CUnitVector3f(0.f, 0.f, 1.f), radius + center.GetZ()));
  frustum.mPlanes.push_back(CPlane(CUnitVector3f(0.f, 0.f, -1.f), -(center.GetZ() - radius)));
  return frustum;
}

// The last two should be for z: the game has those for y twice.
CCollisionFrustum6 CCollisionFrustum6::FromAABox(const CAABox& box) {
  CCollisionFrustum6 frustum;
  frustum.mPlanes.push_back(CPlane(CUnitVector3f(0.f, 1.f, 0.f), box.GetMaxPoint().GetY()));
  frustum.mPlanes.push_back(CPlane(CUnitVector3f(0.f, -1.f, 0.f), -box.GetMinPoint().GetY()));
  frustum.mPlanes.push_back(CPlane(CUnitVector3f(1.f, 0.f, 0.f), box.GetMaxPoint().GetX()));
  frustum.mPlanes.push_back(CPlane(CUnitVector3f(-1.f, 0.f, 0.f), -box.GetMinPoint().GetX()));
  frustum.mPlanes.push_back(CPlane(CUnitVector3f(0.f, 1.f, 0.f), box.GetMaxPoint().GetY()));
  frustum.mPlanes.push_back(CPlane(CUnitVector3f(0.f, -1.f, 0.f), -box.GetMinPoint().GetY()));
  return frustum;
}

CCollisionFrustum6 CCollisionFrustum6::FromSweptSphere(const CSphere& sphere, const CVector3f& sweep) {
  if (close_enough(sweep, CVector3f::skZeroVector, 0.0001f)) {
    return FromSphere(sphere);
  }
  const CVector3f center = sphere.GetCenter();
  const CVector3f end = center + sweep;
  const float radius = sphere.GetRadius();
  const CVector3f direction = sweep.AsNormalized();
  CVector3f side;
  CVector3f top;
  MakeSides(direction, side, top);
  CCollisionFrustum6 frustum;
  frustum.mPlanes.push_back(PlaneOnSphere(AsUnit(direction), end, radius));
  frustum.mPlanes.push_back(PlaneOnSphere(AsUnit(-direction), center, radius));
  frustum.mPlanes.push_back(PlaneOnSphere(AsUnit(top), center, radius));
  frustum.mPlanes.push_back(PlaneOnSphere(AsUnit(-top), center, radius));
  frustum.mPlanes.push_back(PlaneOnSphere(AsUnit(side), center, radius));
  frustum.mPlanes.push_back(PlaneOnSphere(AsUnit(-side), center, radius));
  return frustum;
}

CCollisionFrustum6 CCollisionFrustum6::FromSweptAABox(const CAABox& box, const CVector3f& sweep) {
  if (close_enough(sweep, CVector3f::skZeroVector, 0.0001f)) {
    return FromAABox(box);
  }
  CCollisionFrustum6 frustum;
  const CAABox end = box.GetTranslatedAABox(sweep);
  const CVector3f direction = sweep.AsNormalized();
  CVector3f side;
  CVector3f top;
  MakeSides(direction, side, top);
  frustum.mPlanes.push_back(PlaneOnBox(AsUnit(direction), end));
  frustum.mPlanes.push_back(PlaneOnBox(AsUnit(-direction), box));
  frustum.mPlanes.push_back(PlaneOnBox(AsUnit(top), box));
  frustum.mPlanes.push_back(PlaneOnBox(AsUnit(-top), box));
  frustum.mPlanes.push_back(PlaneOnBox(AsUnit(side), box));
  frustum.mPlanes.push_back(PlaneOnBox(AsUnit(-side), box));
  return frustum;
}

const CPlane& CCollisionFrustum6::FrustumPlaneFromIndex(int index) const { return mPlanes[index]; }

static inline bool IsOutside(const CPlane& plane, const CSphere& sphere) {
  return plane.GetHeight(sphere.GetCenter()) - sphere.GetRadius() > 0.f;
}

static inline bool IsOutside(const CPlane& plane, const CAABox& box) {
  const CUnitVector3f& normal = plane.GetNormal();
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  const CVector3f closest(normal.GetX() >= 0.f ? min.GetX() : max.GetX(), normal.GetY() >= 0.f ? min.GetY() : max.GetY(),
                          normal.GetZ() >= 0.f ? min.GetZ() : max.GetZ());
  return CVector3f::Dot(normal, closest) >= plane.GetConstant();
}

bool CCollisionFrustum6::SphereTouches(const CSphere& sphere) const {
  for (const CPlane& plane : mPlanes) {
    if (IsOutside(plane, sphere)) {
      return false;
    }
  }
  return true;
}

bool CCollisionFrustum6::BoxTouches(const CAABox& box) const {
  for (const CPlane& plane : mPlanes) {
    if (IsOutside(plane, box)) {
      return false;
    }
  }
  return true;
}

bool CCollisionFrustum6::SphereOutside(const CSphere& sphere) const {
  for (const CPlane& plane : mPlanes) {
    if (IsOutside(plane, sphere)) {
      return true;
    }
  }
  return false;
}

bool CCollisionFrustum6::BoxOutside(const CAABox& box) const {
  for (const CPlane& plane : mPlanes) {
    if (IsOutside(plane, box)) {
      return true;
    }
  }
  return false;
}
