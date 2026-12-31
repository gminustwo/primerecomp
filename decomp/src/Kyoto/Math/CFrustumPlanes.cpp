#include "Kyoto/Math/CFrustumPlanes.hpp"

#include "Kyoto/Math/CAABox2f.hpp"
#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/FastSqrt.hpp"

// All but the near one.
const CFrustumPlanes::TPlaneMask CFrustumPlanes::skSkipNearPlane(uchar((1 << kP_Count) - 1 - (1 << kP_Near)));

extern "C" float tanf(float);

typedef CUnitVector3f (*FNormal)(const CVector3f&, const CVector3f&, const CVector3f&);

// Three corners of each plane, for the corner order of the orthographic builder.
static const int kPlaneCorners[6][3] = {
    {1, 5, 4}, {2, 7, 6}, {3, 4, 7}, {2, 6, 5}, {2, 1, 0}, {6, 7, 4},
};

static CUnitVector3f CalculateNormal(const CVector3f& a, const CVector3f& b, const CVector3f& c) {
  return CUnitVector3f(CVector3f::Cross(b - a, c - a));
}

static CUnitVector3f CalculateNormalMirrored(const CVector3f& a, const CVector3f& b,
                                             const CVector3f& c) {
  return CUnitVector3f(CVector3f::Cross(c - a, b - a));
}

static void AddPlanes(CFrustumPlanes::TPlanes& planes, const CFrustumPlanes::TCorners& corners,
                      FNormal normalOf) {
  for (int i = 0; i < 6; ++i) {
    const CVector3f& a = corners[kPlaneCorners[i][0]];
    const CUnitVector3f normal =
        normalOf(a, corners[kPlaneCorners[i][1]], corners[kPlaneCorners[i][2]]);
    planes.push_back(CPlane(normal, CVector3f::Dot(normal, a)));
  }
}

// The corners are still relative to the eye here.
static void AddPerspectivePlanes(CFrustumPlanes::TPlanes& planes,
                                 const CFrustumPlanes::TCorners& corners, const CTransform4f& xf,
                                 float nearZ, float farZ) {
  const CVector3f eye = xf.GetColumn(3);
  const CVector3f nearPoint = xf * CVector3f(-0.f, 0.f, nearZ);
  const CUnitVector3f side0 = CalculateNormal(CVector3f::skZeroVector, corners[1], corners[0]);
  planes.push_back(CPlane(side0, CVector3f::Dot(side0, eye)));
  const CUnitVector3f side1 = CalculateNormal(CVector3f::skZeroVector, corners[3], corners[2]);
  planes.push_back(CPlane(side1, CVector3f::Dot(side1, eye)));
  const CUnitVector3f side2 = CalculateNormal(CVector3f::skZeroVector, corners[0], corners[3]);
  planes.push_back(CPlane(side2, CVector3f::Dot(side2, eye)));
  const CUnitVector3f side3 = CalculateNormal(CVector3f::skZeroVector, corners[2], corners[1]);
  planes.push_back(CPlane(side3, CVector3f::Dot(side3, eye)));
  const CUnitVector3f front = CalculateNormal(corners[0], corners[2], corners[1]);
  const float constant = CVector3f::Dot(front, nearPoint);
  planes.push_back(CPlane(front, constant));
  planes.push_back(CPlane(-front, farZ - constant));
}

static void Translate(CFrustumPlanes::TCorners& corners, const CTransform4f& xf) {
  const CVector3f eye = xf.GetColumn(3);
  for (int i = 0; i < corners.size(); ++i) {
    corners[i] = corners[i] + eye;
  }
}

// The corners of the box that are the least and the most far along a normal.
static inline CVector3f Closest(const CAABox& box, const CVector3f& n) {
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  return CVector3f(CMath::FastFSel(n.GetX(), min.GetX(), max.GetX()),
                   CMath::FastFSel(n.GetY(), min.GetY(), max.GetY()),
                   CMath::FastFSel(n.GetZ(), min.GetZ(), max.GetZ()));
}

static inline bool IsOutside(const CPlane& plane, const CVector3f& point) {
  return CVector3f::Dot(point, plane.GetNormal()) >= plane.GetConstant();
}

CFrustumPlanes CFrustumPlanes::BuildOrthographic(const CTransform4f& xf, const CAABox2f& bounds,
                                                 float nearZ, float farZ, TPlaneMask mask) {
  const CVector2f& min = bounds.GetMinPoint();
  const CVector2f& max = bounds.GetMaxPoint();
  return BuildOrthographicAroundBox(xf,
                                    CAABox(CVector3f(min.GetX(), min.GetY(), nearZ),
                                           CVector3f(max.GetX(), max.GetY(), farZ)),
                                    mask);
}

CFrustumPlanes CFrustumPlanes::BuildOrthographicAroundBox(const CTransform4f& xf,
                                                          const CAABox& box, TPlaneMask mask) {
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  CFrustumPlanes result;
  result.mMask = mask;
  result.mCorners.push_back(CVector3f(min.GetX(), max.GetY(), min.GetZ()));
  result.mCorners.push_back(CVector3f(min.GetX(), min.GetY(), min.GetZ()));
  result.mCorners.push_back(CVector3f(max.GetX(), min.GetY(), min.GetZ()));
  result.mCorners.push_back(CVector3f(max.GetX(), max.GetY(), min.GetZ()));
  result.mCorners.push_back(CVector3f(min.GetX(), max.GetY(), max.GetZ()));
  result.mCorners.push_back(CVector3f(min.GetX(), min.GetY(), max.GetZ()));
  result.mCorners.push_back(CVector3f(max.GetX(), min.GetY(), max.GetZ()));
  result.mCorners.push_back(CVector3f(max.GetX(), max.GetY(), max.GetZ()));
  for (int i = 0; i < 8; ++i) {
    result.mCorners[i] = xf * result.mCorners[i];
  }
  AddPlanes(result.mPlanes, result.mCorners, CalculateNormal);
  return result;
}

CFrustumPlanes CFrustumPlanes::BuildPerspectiveAroundBox(const CTransform4f& xf,
                                                         const CAABox& box, TPlaneMask mask) {
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  const float scale = max.GetZ() / min.GetZ();
  CFrustumPlanes result;
  result.mMask = mask;
  result.mCorners.push_back(CVector3f(max.GetX(), max.GetY(), min.GetZ()));
  result.mCorners.push_back(CVector3f(max.GetX(), min.GetY(), min.GetZ()));
  result.mCorners.push_back(CVector3f(min.GetX(), min.GetY(), min.GetZ()));
  result.mCorners.push_back(CVector3f(min.GetX(), max.GetY(), min.GetZ()));
  result.mCorners.push_back(CVector3f(max.GetX() * scale, max.GetY() * scale, max.GetZ()));
  result.mCorners.push_back(CVector3f(max.GetX() * scale, min.GetY() * scale, max.GetZ()));
  result.mCorners.push_back(CVector3f(min.GetX() * scale, min.GetY() * scale, max.GetZ()));
  result.mCorners.push_back(CVector3f(min.GetX() * scale, max.GetY() * scale, max.GetZ()));
  for (int i = 0; i < 8; ++i) {
    result.mCorners[i] = xf.Rotate(result.mCorners[i]);
  }
  AddPerspectivePlanes(result.mPlanes, result.mCorners, xf, min.GetZ(), max.GetZ());
  Translate(result.mCorners, xf);
  return result;
}

CFrustumPlanes CFrustumPlanes::BuildPerspectiveFromFOV(const CTransform4f& xf,
                                                       const CAbsAngle& fov, float aspect,
                                                       float nearZ, float farZ, TPlaneMask mask) {
  const float halfHeight = tanf(fov.AsRadians() * 0.5f) * nearZ;
  const float halfWidth = halfHeight * aspect;
  const CAABox2f bounds(CVector2f(-halfWidth, -halfHeight), CVector2f(halfWidth, halfHeight));
  return BuildPerspectiveFromNearPlane(xf, bounds, nearZ, farZ, mask);
}

CFrustumPlanes CFrustumPlanes::BuildPerspectiveFromNearPlane(const CTransform4f& xf,
                                                             const CAABox2f& bounds, float nearZ,
                                                             float farZ, TPlaneMask mask) {
  const CVector2f& min = bounds.GetMinPoint();
  const CVector2f& max = bounds.GetMaxPoint();
  const float scale = farZ / nearZ;
  CFrustumPlanes result;
  result.mMask = mask;
  result.mCorners.push_back(xf.Rotate(CVector3f(min.GetX(), max.GetY(), nearZ)));
  result.mCorners.push_back(xf.Rotate(CVector3f(min.GetX(), min.GetY(), nearZ)));
  result.mCorners.push_back(xf.Rotate(CVector3f(max.GetX(), min.GetY(), nearZ)));
  result.mCorners.push_back(xf.Rotate(CVector3f(max.GetX(), max.GetY(), nearZ)));
  const CVector2f farMin = min * scale;
  const CVector2f farMax = max * scale;
  result.mCorners.push_back(xf.Rotate(CVector3f(farMin.GetX(), farMax.GetY(), farZ)));
  result.mCorners.push_back(xf.Rotate(CVector3f(farMin.GetX(), farMin.GetY(), farZ)));
  result.mCorners.push_back(xf.Rotate(CVector3f(farMax.GetX(), farMin.GetY(), farZ)));
  result.mCorners.push_back(xf.Rotate(CVector3f(farMax.GetX(), farMax.GetY(), farZ)));
  AddPerspectivePlanes(result.mPlanes, result.mCorners, xf, nearZ, farZ);
  Translate(result.mCorners, xf);
  return result;
}

CFrustumPlanes CFrustumPlanes::BuildFromWorldCorners(const TCorners& corners, TPlaneMask mask) {
  CFrustumPlanes result;
  if (corners.size() < 8) {
    return result;
  }
  result.mCorners = corners;
  result.mMask = mask;
  AddPlanes(result.mPlanes, result.mCorners, CalculateNormal);
  return result;
}

CFrustumPlanes CFrustumPlanes::BuildTransformedUsing8Corners(const CTransform4f& xf,
                                                             const CFrustumPlanes& frustum) {
  CFrustumPlanes result;
  if (frustum.mCorners.size() < 8) {
    return result;
  }
  TCorners corners;
  for (int i = 0; i < frustum.mCorners.size(); ++i) {
    corners.push_back(xf * frustum.mCorners[i]);
  }
  result.mCorners = corners;
  result.mMask = frustum.mMask;
  AddPlanes(result.mPlanes, result.mCorners,
            CMath::IsTransformMirrored(xf) ? CalculateNormalMirrored : CalculateNormal);
  return result;
}

bool CFrustumPlanes::BoxInFrustumPlanes(const CAABox& box) const {
  for (int i = 0; i < mPlanes.size(); ++i) {
    if (UsesPlane(i) && IsOutside(mPlanes[i], Closest(box, mPlanes[i].GetNormal()))) {
      return false;
    }
  }
  return true;
}

bool CFrustumPlanes::BoxInFrustumPlanesSkipNearPlane(const CAABox& box) const {
  for (int i = 0; i < 6; ++i) {
    if (i != kP_Near && UsesPlane(i) &&
        IsOutside(mPlanes[i], Closest(box, mPlanes[i].GetNormal()))) {
      return false;
    }
  }
  return true;
}

bool CFrustumPlanes::BoxInFrustumPlanes(
    const rstl::optional_object< CAABox, false >& box) const {
  if (mPlanes.size() == 0) {
    return true;
  }
  if (!box.valid()) {
    return false;
  }
  return BoxInFrustumPlanes(*box);
}

void CFrustumPlanes::CRange::SetRange(float range) {
  mRange = range;
  for (int i = 0; i < 4; ++i) {
    mSideRanges[i] = range;
  }
}

void CFrustumPlanes::CRange::ExpandRangeToIncludePoint(const CFrustumPlanes& frustum,
                                                       CVector3f point) {
  for (int i = 0; i < 4; ++i) {
    const float range = mRange + frustum.mPlanes[i].GetHeight(point);
    if (range > mSideRanges[i]) {
      mSideRanges[i] = range;
    }
  }
}

// The sides count even when the mask leaves them out. Only the last side decides whether a box in
// range is also in the frustum.
bool CFrustumPlanes::BoxInFrustumPlanesAndRange(const CAABox& box, const CRange& range,
                                                bool& inRange) const {
  inRange = true;
  float height = 0.f;
  for (int i = 0; i < 4; ++i) {
    height = mPlanes[i].GetHeight(Closest(box, mPlanes[i].GetNormal()));
    if (!(height <= range.GetSideRange(i))) {
      inRange = false;
      return false;
    }
  }
  if (!(height < 0.f)) {
    return false;
  }
  for (int i = kP_Near; i < mPlanes.size(); ++i) {
    if (UsesPlane(i) && IsOutside(mPlanes[i], Closest(box, mPlanes[i].GetNormal()))) {
      return false;
    }
  }
  return true;
}

CFrustumPlanes::EBoxCheck
CFrustumPlanes::BoxFrustumPlanesCheckExclude(const CAABox& box, const TPlaneMask& exclude) const {
  EBoxCheck result = kBC_Inside;
  for (int i = 0; i < 6; ++i) {
    if (!UsesPlane(i) || exclude.Has(static_cast< EPlane >(i))) {
      continue;
    }
    const CPlane& plane = mPlanes[i];
    if (IsOutside(plane, box.ClosestPointAlongVector(plane.GetNormal()))) {
      return kBC_Outside;
    }
    if (result == kBC_Inside &&
        IsOutside(plane, box.FurthestPointAlongVector(plane.GetNormal()))) {
      result = kBC_Crossing;
    }
  }
  return result;
}

CFrustumPlanes::EBoxCheck CFrustumPlanes::BoxFrustumPlanesCheck(const CAABox& box) const {
  EBoxCheck result = kBC_Inside;
  for (int i = 0; i < mPlanes.size(); ++i) {
    if (!UsesPlane(i)) {
      continue;
    }
    const CPlane& plane = mPlanes[i];
    if (IsOutside(plane, box.ClosestPointAlongVector(plane.GetNormal()))) {
      return kBC_Outside;
    }
    if (result == kBC_Inside &&
        IsOutside(plane, box.FurthestPointAlongVector(plane.GetNormal()))) {
      result = kBC_Crossing;
    }
  }
  return result;
}

rstl::optional_object< CFrustumPlanes::SClippedSegment >
CFrustumPlanes::ClipLineSegment(const CVector3f& start, const CVector3f& end) const {
  SClippedSegment segment(start, end);
  for (int i = 0; i < mPlanes.size(); ++i) {
    if (!UsesPlane(i)) {
      continue;
    }
    const CPlane& plane = mPlanes[i];
    const bool startOutside = IsOutside(plane, segment.mStart);
    const bool endOutside = IsOutside(plane, segment.mEnd);
    if (startOutside && endOutside) {
      return rstl::optional_object< SClippedSegment >();
    }
    if (startOutside) {
      segment.mStart = plane.ClipLineSegmentVector(segment.mStart, segment.mEnd);
      segment.mStartClipped = true;
    } else if (endOutside) {
      segment.mEnd = plane.ClipLineSegmentVector(segment.mEnd, segment.mStart);
      segment.mEndClipped = true;
    }
  }
  return segment;
}

CFrustumPlanes::EBoxCheck CFrustumPlanes::BoxFrustumPlanesCheck(
    const rstl::optional_object< CAABox, false >& box) const {
  if (mPlanes.size() == 0) {
    return kBC_Inside;
  }
  if (!box.valid()) {
    return kBC_Outside;
  }
  return BoxFrustumPlanesCheck(*box);
}

bool CFrustumPlanes::SphereInFrustumPlanes(const CSphere& sphere) const {
  for (int i = 0; i < mPlanes.size(); ++i) {
    if (UsesPlane(i) && mPlanes[i].GetHeight(sphere.GetCenter()) - sphere.GetRadius() > 0.f) {
      return false;
    }
  }
  return true;
}

CFrustumPlanes::EBoxCheck CFrustumPlanes::SpherePlanesCheck(const CSphere& sphere) const {
  EBoxCheck result = kBC_Inside;
  for (int i = 0; i < mPlanes.size(); ++i) {
    if (!UsesPlane(i)) {
      continue;
    }
    const float height = mPlanes[i].GetHeight(sphere.GetCenter());
    if (height > -sphere.GetRadius()) {
      result = kBC_Crossing;
    }
    if (height > sphere.GetRadius()) {
      return kBC_Outside;
    }
  }
  return result;
}

bool CFrustumPlanes::PointInFrustumPlanes(const CVector3f& point) const {
  for (int i = 0; i < mPlanes.size(); ++i) {
    if (UsesPlane(i) && IsOutside(mPlanes[i], point)) {
      return false;
    }
  }
  return true;
}

float CFrustumPlanes::BoxDistanceOutsideFrustum(const CAABox& box) const {
  float sum = 0.f;
  for (int i = 0; i < mPlanes.size(); ++i) {
    if (UsesPlane(i)) {
      const float height = mPlanes[i].GetHeight(Closest(box, mPlanes[i].GetNormal()));
      sum += CMath::FastFSel(height, height * height, 0.f);
    }
  }
  if (__builtin_fabsf(sum) < 1e-5f) {
    return 0.f;
  }
  return FastSqrtF(sum);
}

float CFrustumPlanes::BoxPercentageOutsideFrustum(const CAABox& box) const {
  float inside = 1.f;
  for (int i = 0; i < mPlanes.size(); ++i) {
    if (!UsesPlane(i)) {
      continue;
    }
    const CPlane& plane = mPlanes[i];
    const float closest = plane.GetHeight(box.ClosestPointAlongVector(plane.GetNormal()));
    if (closest > 0.f) {
      inside = 0.f;
      break;
    }
    const float furthest = plane.GetHeight(box.FurthestPointAlongVector(plane.GetNormal()));
    if (furthest > 0.f) {
      inside *= 1.f - furthest * FastReciprocalF(furthest - closest);
      if (!(inside > 0.f)) {
        break;
      }
    }
  }
  return 1.f - inside;
}

CFrustumPlanes::CFrustumPlanes(const TPlanes& planes, const TCorners& corners,
                               const TPlaneMask& mask)
: mPlanes(planes), mCorners(corners), mMask(mask) {}
