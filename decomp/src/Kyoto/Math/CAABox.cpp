#include "Kyoto/Math/CAABox.hpp"

#include "Kyoto/Math/CAAPlane.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"

#include "Simd.hpp"

const CAABox CAABox::skInvertedBox(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
const CAABox CAABox::skZeroBox(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f));

static const float kS = 0.70710677f;

static const CVector3f kEdgeNormals[12] = {
    CVector3f(kS, 0.f, -kS),  CVector3f(-0.f, -kS, -kS), CVector3f(-kS, 0.f, -kS),
    CVector3f(-0.f, kS, -kS), CVector3f(-kS, 0.f, kS),   CVector3f(-0.f, -kS, kS),
    CVector3f(kS, 0.f, kS),   CVector3f(-0.f, kS, kS),   CVector3f(kS, kS, 0.f),
    CVector3f(kS, -kS, 0.f),  CVector3f(-kS, -kS, 0.f),  CVector3f(-kS, kS, 0.f),
};

static const int kNumOctTreeChildren[8] = {1, 2, 2, 4, 2, 4, 4, 8};

CAABox::CAABox(CInputStream& in) : mMin(in), mMax(in) {}

void CAABox::PutTo(COutputStream& out) const {
  mMin.PutTo(out);
  mMax.PutTo(out);
}

const CVector3f& CAABox::GetEdgeNormal(int edge) { return kEdgeNormals[edge]; }

int CAABox::GetNumOctTreeChildren(EAxisSplits splits) { return kNumOctTreeChildren[splits]; }

// The game loads each point straight into a vector register.
static inline float32x4_t LoadMin(const CVector3f& v) { return vld1q_f32(v.GetPtr()); }
static inline float32x4_t LoadPoint(const CVector3f& v, ulong w) {
  const ulong z = *reinterpret_cast< const uint* >(v.GetPtr() + 2);
  return vcombine_f32(vld1_f32(v.GetPtr()), vcreate_f32(z | w));
}

bool CAABox::DoBoundsOverlap(const CAABox& other) const {
  const float32x4_t max = LoadPoint(mMax, 0);
  const float32x4_t otherMax = LoadPoint(other.mMax, 0);
  uint32x4_t apart = vorrq_u32(vcgtq_f32(LoadMin(mMin), otherMax), vcgtq_f32(LoadMin(other.mMin), max));
  apart = vsetq_lane_u32(0, apart, 3);
  uint32x2_t sum = vadd_u32(vget_low_u32(apart), vget_high_u32(apart));
  sum = vpadd_u32(sum, sum);
  return vget_lane_u32(sum, 0) == 0;
}

bool CAABox::DoBoundsOverlapXY(const CAABox& other) const {
  if (mMin.GetX() > other.mMax.GetX()) {
    return false;
  }
  if (mMax.GetX() < other.mMin.GetX()) {
    return false;
  }
  if (mMin.GetY() > other.mMax.GetY()) {
    return false;
  }
  if (mMax.GetY() < other.mMin.GetY()) {
    return false;
  }
  return true;
}

bool CAABox::DoBoundsOverlapXZ(const CAABox& other) const {
  if (mMin.GetX() > other.mMax.GetX()) {
    return false;
  }
  if (mMax.GetX() < other.mMin.GetX()) {
    return false;
  }
  if (mMin.GetZ() > other.mMax.GetZ()) {
    return false;
  }
  if (mMax.GetZ() < other.mMin.GetZ()) {
    return false;
  }
  return true;
}

bool CAABox::DoBoundsOverlapYZ(const CAABox& other) const {
  if (mMin.GetY() > other.mMax.GetY()) {
    return false;
  }
  if (mMax.GetY() < other.mMin.GetY()) {
    return false;
  }
  if (mMin.GetZ() > other.mMax.GetZ()) {
    return false;
  }
  if (mMax.GetZ() < other.mMin.GetZ()) {
    return false;
  }
  return true;
}

void CAABox::AccumulateBounds(const CVector3f& point) {
  mMin.SetX(CMath::FastMin(point.GetX(), mMin.GetX()));
  mMin.SetY(CMath::FastMin(point.GetY(), mMin.GetY()));
  mMin.SetZ(CMath::FastMin(point.GetZ(), mMin.GetZ()));
  mMax.SetX(CMath::FastMax(point.GetX(), mMax.GetX()));
  mMax.SetY(CMath::FastMax(point.GetY(), mMax.GetY()));
  mMax.SetZ(CMath::FastMax(point.GetZ(), mMax.GetZ()));
}

bool CAABox::Inside(const CAABox& other) const {
  if (!(mMin.GetX() >= other.mMin.GetX()) || !(mMax.GetX() <= other.mMax.GetX()) ||
      !(mMin.GetY() >= other.mMin.GetY()) || !(mMax.GetY() <= other.mMax.GetY()) ||
      !(mMin.GetZ() >= other.mMin.GetZ()) || !(mMax.GetZ() <= other.mMax.GetZ())) {
    return false;
  }
  return true;
}

bool CAABox::InsidePlane(const CPlane& plane) const {
  return !(CVector3f::Dot(ClosestPointAlongVector(plane.GetNormal()), plane.GetNormal()) >=
           plane.GetConstant());
}

float CAABox::GetHeightFromPlane(const CPlane& plane) const {
  return CVector3f::Dot(ClosestPointAlongVector(plane.GetNormal()), plane.GetNormal()) -
         plane.GetConstant();
}

static inline float SumLanes(float32x4_t v) {
  float32x2_t sum = vadd_f32(vget_high_f32(v), vget_low_f32(v));
  return vget_lane_f32(vpadd_f32(sum, sum), 0);
}

// Transforming the two extreme corners per row covers all eight.
CAABox CAABox::GetTransformedAABox(const CTransform4f& xf) const {
  const ulong kOneInW = 0x3f80000000000000ul;
  const float32x4_t min = LoadPoint(mMin, kOneInW);
  const float32x4_t max = LoadPoint(mMax, kOneInW);
  const float32x4_t row0 = vld1q_f32(xf.GetRowPtr(0));
  const float32x4_t row1 = vld1q_f32(xf.GetRowPtr(1));
  const float32x4_t row2 = vld1q_f32(xf.GetRowPtr(2));
  const float32x4_t a0 = vmulq_f32(row0, min);
  const float32x4_t b0 = vmulq_f32(row0, max);
  const float32x4_t a1 = vmulq_f32(min, row1);
  const float32x4_t b1 = vmulq_f32(max, row1);
  const float32x4_t a2 = vmulq_f32(min, row2);
  const float32x4_t b2 = vmulq_f32(max, row2);
  return CAABox(CVector3f(SumLanes(vminq_f32(a0, b0)), SumLanes(vminq_f32(a1, b1)),
                          SumLanes(vminq_f32(a2, b2))),
                CVector3f(SumLanes(vmaxq_f32(a0, b0)), SumLanes(vmaxq_f32(a1, b1)),
                          SumLanes(vmaxq_f32(a2, b2))));
}

CAABox CAABox::GetTranslatedAABox(const CVector3f& offset) const {
  return CAABox(mMin + offset, mMax + offset);
}

CAABox CAABox::MakeScaledAABox(const CVector3f& scale) const {
  const CVector3f half = CVector3f::ByElementMultiply(mMax - mMin, scale) * 0.5f;
  const CVector3f center = (mMax + mMin) * 0.5f;
  return CAABox(center - half, center + half);
}

CVector3f CAABox::GetCenterPoint() const { return (mMin + mMax) * 0.5f; }

CAABox CAABox::MakeScaledAABoxAroundOrigin(const CVector3f& scale) const {
  return CAABox(CVector3f::ByElementMultiply(mMin, scale),
                CVector3f::ByElementMultiply(scale, mMax));
}

CAABox CAABox::MakePaddedAABox(const CVector3f& padding) const {
  return CAABox(mMin - padding, padding + mMax);
}

CVector3f CAABox::ClampToBox(const CVector3f& point) const {
  return CVector3f(
      CMath::FastMin(CMath::FastMax(mMin.GetX(), point.GetX()), mMax.GetX()),
      CMath::FastMin(CMath::FastMax(mMin.GetY(), point.GetY()), mMax.GetY()),
      CMath::FastMin(CMath::FastMax(mMin.GetZ(), point.GetZ()), mMax.GetZ()));
}

CAABox CAABox::GetBooleanIntersection(const CAABox& other) const {
  return CAABox(CVector3f(CMath::FastMax(mMin.GetX(), other.mMin.GetX()),
                          CMath::FastMax(mMin.GetY(), other.mMin.GetY()),
                          CMath::FastMax(mMin.GetZ(), other.mMin.GetZ())),
                CVector3f(CMath::FastMin(mMax.GetX(), other.mMax.GetX()),
                          CMath::FastMin(mMax.GetY(), other.mMax.GetY()),
                          CMath::FastMin(mMax.GetZ(), other.mMax.GetZ())));
}

bool CAABox::Invalid() const {
  const CVector3f size = mMax - mMin;
  return CMath::FastMin(CMath::FastMin(size.GetX(), size.GetY()), size.GetZ()) < 0.f;
}

float CAABox::GetSurfaceArea() const {
  const CVector3f size = mMax - mMin;
  return 2.f * size.GetX() * size.GetZ() +
         (size.GetX() * (2.f * size.GetY()) + (2.f * size.GetY()) * size.GetZ());
}

float CAABox::GetVolume() const {
  const CVector3f size = mMax - mMin;
  return size.GetX() * size.GetY() * size.GetZ();
}

// Bit 0 is X, bit 1 is Z, bit 2 is Y (the GameCube game: X, Y, Z).
CVector3f CAABox::GetPoint(int point) const {
  const CVector3f* points[2] = {&mMin, &mMax};
  return CVector3f(points[(point >> 0) & 1]->GetX(), points[(point >> 2) & 1]->GetY(),
                   points[(point >> 1) & 1]->GetZ());
}

CVector3f CAABox::GetPointNormal(int point) const {
  static const float kSigns[2] = {-kS, kS};
  return CVector3f(-kSigns[(point >> 0) & 1], kSigns[(point >> 2) & 1], kSigns[(point >> 1) & 1]);
}

bool CAABox::PointInside(const CVector3f& point) const {
  if (!(point.GetX() >= mMin.GetX())) {
    return false;
  }
  if (!(point.GetX() <= mMax.GetX())) {
    return false;
  }
  if (!(point.GetY() >= mMin.GetY())) {
    return false;
  }
  if (!(point.GetY() <= mMax.GetY())) {
    return false;
  }
  if (!(point.GetZ() >= mMin.GetZ())) {
    return false;
  }
  return point.GetZ() <= mMax.GetZ();
}

CVector3f CAABox::FurthestPointAlongVector(const CVector3f& dir) const {
  return CVector3f(CMath::FastFSelRef(dir.GetX(), mMax.GetPtr()[0], mMin.GetPtr()[0]),
                   CMath::FastFSelRef(dir.GetY(), mMax.GetPtr()[1], mMin.GetPtr()[1]),
                   CMath::FastFSelRef(dir.GetZ(), mMax.GetPtr()[2], mMin.GetPtr()[2]));
}

CVector3f CAABox::ClosestPointAlongVector(const CVector3f& dir) const {
  return CVector3f(CMath::FastFSelRef(dir.GetX(), mMin.GetPtr()[0], mMax.GetPtr()[0]),
                   CMath::FastFSelRef(dir.GetY(), mMin.GetPtr()[1], mMax.GetPtr()[1]),
                   CMath::FastFSelRef(dir.GetZ(), mMin.GetPtr()[2], mMax.GetPtr()[2]));
}

float CAABox::DistanceSquaredToPoint(const CVector3f& point) const {
  const CVector3f half = (mMax - mMin) * 0.5f;
  const CVector3f center = (mMax + mMin) * 0.5f;
  const CVector3f outside(
      CMath::FastMax(0.f, __builtin_fabsf(point.GetX() - center.GetX()) - half.GetX()),
      CMath::FastMax(0.f, __builtin_fabsf(point.GetY() - center.GetY()) - half.GetY()),
      CMath::FastMax(0.f, __builtin_fabsf(point.GetZ() - center.GetZ()) - half.GetZ()));
  return outside.MagSquared();
}

float CAABox::GetBoundingRadius() const {
  return CMath::SqrtF((mMax - mMin).MagSquared() * 0.25f);
}

float CAABox::GetBoundingRadiusSquared() const { return (mMax - mMin).MagSquared() * 0.25f; }

CVector3f CAABox::GetCenterTop() const {
  return CVector3f((mMin.GetX() + mMax.GetX()) * 0.5f, mMax.GetY(),
                   (mMin.GetZ() + mMax.GetZ()) * 0.5f);
}

CVector3f CAABox::GetCenterBottom() const {
  return CVector3f((mMin.GetX() + mMax.GetX()) * 0.5f, mMin.GetY(),
                   (mMin.GetZ() + mMax.GetZ()) * 0.5f);
}

float CAABox::DistanceBetween(const CAABox& a, const CAABox& b) {
  uint overlap = 0;
  if (!(a.mMin.GetX() > b.mMax.GetX()) && !(a.mMax.GetX() < b.mMin.GetX())) {
    overlap |= 1;
  }
  if (!(a.mMin.GetY() > b.mMax.GetY()) && !(a.mMax.GetY() < b.mMin.GetY())) {
    overlap |= 2;
  }
  if (!(a.mMin.GetZ() > b.mMax.GetZ()) && !(a.mMax.GetZ() < b.mMin.GetZ())) {
    overlap |= 4;
  }

  const bool xLess = a.mMax.GetX() < b.mMin.GetX();
  const bool yLess = a.mMax.GetY() < b.mMin.GetY();
  const bool zLess = a.mMax.GetZ() < b.mMin.GetZ();
  const CVector3f from((xLess ? a.mMax : a.mMin).GetX(), (yLess ? a.mMax : a.mMin).GetY(),
                       (zLess ? a.mMax : a.mMin).GetZ());
  const CVector3f to((xLess ? b.mMin : b.mMax).GetX(), (yLess ? b.mMin : b.mMax).GetY(),
                     (zLess ? b.mMin : b.mMax).GetZ());
  switch (overlap) {
  case 0:
    return (from - to).Magnitude();
  case 1:
    return CVector2f(from.GetY() - to.GetY(), from.GetZ() - to.GetZ()).Magnitude();
  case 2:
    return CVector2f(from.GetX() - to.GetX(), from.GetZ() - to.GetZ()).Magnitude();
  case 3:
    return __builtin_fabsf(from.GetZ() - to.GetZ());
  case 4:
    return CVector2f(from.GetX() - to.GetX(), from.GetY() - to.GetY()).Magnitude();
  case 5:
    return __builtin_fabsf(from.GetY() - to.GetY());
  case 6:
    return __builtin_fabsf(from.GetX() - to.GetX());
  default:
    return 0.f;
  }
}

namespace {
// The part of the triangle that is left while TriangleOverlaps cuts it with the box's planes.
struct SClipPolygon {
  int mCount;
  CVector3f mPoints[10];
};
} // namespace

bool CAABox::TriangleOverlaps(const CVector3f& a, const CVector3f& b, const CVector3f& c) const {
  if (PointInside(a) || PointInside(b) || PointInside(c)) {
    return true;
  }

  SClipPolygon polygons[2];
  polygons[1].mCount = 0;
  polygons[0].mPoints[0] = a;
  polygons[0].mPoints[1] = b;
  polygons[0].mPoints[2] = c;
  polygons[0].mCount = 3;
  int from = 0;
  int to = 1;
  for (int i = 0; i < 6; ++i) {
    const int axis = i % 3;
    const float limit = i < 3 ? mMin.GetPtr()[axis] : -mMax.GetPtr()[axis];
    const CAAPlane plane(axis, limit,
                         i < 3 ? CAAPlane::kND_Positive : CAAPlane::kND_Negative);
    const SClipPolygon& in = polygons[from];
    SClipPolygon& out = polygons[to];
    out.mCount = 0;
    if (in.mCount <= 0) {
      return false;
    }
    bool inside = plane.IsInFront(in.mPoints[0]);
    for (int j = 0; j < in.mCount; ++j) {
      const CVector3f& next = in.mPoints[j == in.mCount - 1 ? 0 : j + 1];
      if (inside) {
        out.mPoints[out.mCount] = in.mPoints[j];
        ++out.mCount;
      }
      const bool nextInside = plane.IsInFront(next);
      if (inside != nextInside) {
        out.mPoints[out.mCount] = plane.ClipLineSegmentVector(in.mPoints[j], next);
        ++out.mCount;
      }
      inside = nextInside;
    }
    if (out.mCount == 0) {
      return false;
    }
    from ^= 1;
    to ^= 1;
  }
  return true;
}

CAABox CAABox::MakeOctTreeChildBox(EAxisSplits splits, int child) const {
  // The axes each set of splits cuts, -1 where a table isn't used for it.
  static const int kOnlyAxis[8] = {-1, 0, 1, -1, 2, -1, -1, -1};
  static const int kFirstAxis[8] = {-1, -1, -1, 0, -1, 0, 1, -1};
  static const int kSecondAxis[8] = {-1, -1, -1, 1, -1, 2, 2, -1};

  float min[3] = {mMin.GetX(), mMin.GetY(), mMin.GetZ()};
  float max[3] = {mMax.GetX(), mMax.GetY(), mMax.GetZ()};
  switch (splits) {
  case kAS_X:
  case kAS_Y:
  case kAS_Z: {
    const int axis = kOnlyAxis[splits];
    const float middle = (max[axis] + min[axis]) * 0.5f;
    if (child == 0) {
      max[axis] = middle;
    } else {
      min[axis] = middle;
    }
    break;
  }
  case kAS_XY:
  case kAS_XZ:
  case kAS_YZ: {
    const CVector3f center = GetCenterPoint();
    const int first = kFirstAxis[splits];
    const int second = kSecondAxis[splits];
    switch (child) {
    case 0:
      max[first] = center.GetPtr()[first];
      max[second] = center.GetPtr()[second];
      break;
    case 1:
      min[first] = center.GetPtr()[first];
      max[second] = center.GetPtr()[second];
      break;
    case 2:
      min[second] = center.GetPtr()[second];
      max[first] = center.GetPtr()[first];
      break;
    case 3:
      min[first] = center.GetPtr()[first];
      min[second] = center.GetPtr()[second];
      break;
    }
    break;
  }
  case kAS_XYZ: {
    const CVector3f center = GetCenterPoint();
    (child & 1 ? min : max)[0] = center.GetX();
    (child & 2 ? min : max)[1] = center.GetY();
    (child & 4 ? min : max)[2] = center.GetZ();
    break;
  }
  default:
    break;
  }
  return CAABox(CVector3f(min[0], min[1], min[2]), CVector3f(max[0], max[1], max[2]));
}
