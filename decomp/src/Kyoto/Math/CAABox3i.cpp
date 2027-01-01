#include "Kyoto/Math/CAABox3i.hpp"

#include "Kyoto/Math/CMath.hpp"

const CAABox3i CAABox3i::skNullBox = CAABox3i();

CAABox3i::CAABox3i(const CVector3i& min, const CVector3i& max) : mMin(min), mMax(max) {}

CAABox3i::CAABox3i(CInputStream& in) : mMin(in), mMax(in) {}

void CAABox3i::PutTo(COutputStream& out) const {
  mMin.PutTo(out);
  mMax.PutTo(out);
}

CAABox3i::SEdgeVertices CAABox3i::GetEdgeVertexIndices(int edge) {
  return GetEdgeVertexIndices(EBoxEdgeId(edge));
}

CAABox3i::SEdgeVertices CAABox3i::GetEdgeVertexIndices(EBoxEdgeId edge) {
  switch (edge) {
  case kBE_Edge0:
  default:
    return SEdgeVertices(4, 0);
  case kBE_Edge1:
    return SEdgeVertices(0, 1);
  case kBE_Edge2:
    return SEdgeVertices(1, 5);
  case kBE_Edge3:
    return SEdgeVertices(5, 4);
  case kBE_Edge4:
    return SEdgeVertices(7, 3);
  case kBE_Edge5:
    return SEdgeVertices(3, 2);
  case kBE_Edge6:
    return SEdgeVertices(2, 6);
  case kBE_Edge7:
    return SEdgeVertices(6, 7);
  case kBE_Edge8:
    return SEdgeVertices(4, 6);
  case kBE_Edge9:
    return SEdgeVertices(0, 2);
  case kBE_Edge10:
    return SEdgeVertices(1, 3);
  case kBE_Edge11:
    return SEdgeVertices(5, 7);
  }
}

bool CAABox3i::DoBoundsOverlap(const CAABox3i& other) const {
  return other.mMin.GetX() <= mMax.GetX() && mMin.GetX() <= other.mMax.GetX() &&
         other.mMin.GetY() <= mMax.GetY() && mMin.GetY() <= other.mMax.GetY() &&
         other.mMin.GetZ() <= mMax.GetZ() && mMin.GetZ() <= other.mMax.GetZ();
}

void CAABox3i::AccumulateBounds(const CVector3i& point) {
  if (point.GetX() < mMin.GetX()) {
    mMin.SetX(point.GetX());
  }
  if (point.GetY() < mMin.GetY()) {
    mMin.SetY(point.GetY());
  }
  if (point.GetZ() < mMin.GetZ()) {
    mMin.SetZ(point.GetZ());
  }
  if (point.GetX() > mMax.GetX()) {
    mMax.SetX(point.GetX());
  }
  if (point.GetY() > mMax.GetY()) {
    mMax.SetY(point.GetY());
  }
  if (point.GetZ() > mMax.GetZ()) {
    mMax.SetZ(point.GetZ());
  }
}

bool CAABox3i::Inside(const CAABox3i& other) const {
  return mMin.GetX() >= other.mMin.GetX() && mMax.GetX() <= other.mMax.GetX() &&
         mMin.GetY() >= other.mMin.GetY() && mMax.GetY() <= other.mMax.GetY() &&
         mMin.GetZ() >= other.mMin.GetZ() && mMax.GetZ() <= other.mMax.GetZ();
}

CVector3i CAABox3i::ClampToBox(const CVector3i& point) const {
  return CVector3i::FromXYZ(CMath::Clamp(mMin.GetX(), point.GetX(), mMax.GetX()),
                            CMath::Clamp(mMin.GetY(), point.GetY(), mMax.GetY()),
                            CMath::Clamp(mMin.GetZ(), point.GetZ(), mMax.GetZ()));
}

// What both ranges have in common; false when there is nothing.
static inline bool Intersect(int minA, int maxA, int minB, int maxB, int& min, int& max) {
  if (minA <= minB && maxA >= maxB) {
    min = minB;
    max = maxB;
  } else if (minB <= minA && maxB >= maxA) {
    min = minA;
    max = maxA;
  } else if (minB <= minA && maxB >= minA) {
    min = minA;
    max = maxB;
  } else if (minB <= maxA && maxB >= maxA) {
    min = minB;
    max = maxA;
  } else {
    return false;
  }
  return true;
}

CAABox3i CAABox3i::GetBooleanIntersection(const CAABox3i& other) const {
  CVector3i min = CVector3i::skZeroVector;
  CVector3i max = CVector3i::skZeroVector;
  int low, high;
  if (Intersect(mMin.GetX(), mMax.GetX(), other.mMin.GetX(), other.mMax.GetX(), low, high)) {
    min.SetX(low);
    max.SetX(high);
  }
  if (Intersect(mMin.GetY(), mMax.GetY(), other.mMin.GetY(), other.mMax.GetY(), low, high)) {
    min.SetY(low);
    max.SetY(high);
  }
  if (Intersect(mMin.GetZ(), mMax.GetZ(), other.mMin.GetZ(), other.mMax.GetZ(), low, high)) {
    min.SetZ(low);
    max.SetZ(high);
  }
  return CAABox3i(min, max);
}

bool CAABox3i::Invalid() const {
  if (mMin.GetX() > mMax.GetX() && mMin.GetY() > mMax.GetY() && mMin.GetZ() > mMax.GetZ()) {
    return true;
  }
  return mMin == CVector3i::skZeroVector && mMax == CVector3i::skZeroVector;
}

int CAABox3i::GetVolume() const {
  const CVector3i size = mMax - mMin;
  return size.GetX() * size.GetZ() * size.GetY();
}

CVector3i CAABox3i::GetCenterPoint() const { return (mMin + mMax) / 2; }

// Bit 0 is X, bit 1 is Z, bit 2 is Y, as in CAABox.
CVector3i CAABox3i::GetPoint(int point) const {
  const CVector3i* points[2] = {&mMin, &mMax};
  return CVector3i::FromRightForwardUp(points[(point >> 0) & 1]->GetX(),
                                       points[(point >> 1) & 1]->GetZ(),
                                       points[(point >> 2) & 1]->GetY());
}

bool CAABox3i::PointInside(const CVector3i& point) const {
  return point.GetX() >= mMin.GetX() && point.GetX() <= mMax.GetX() &&
         point.GetY() >= mMin.GetY() && point.GetY() <= mMax.GetY() &&
         point.GetZ() >= mMin.GetZ() && point.GetZ() <= mMax.GetZ();
}
