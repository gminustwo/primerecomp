#include "Kyoto/Math/CAABox2i.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

static inline int Min(int a, int b) { return a < b ? a : b; }
static inline int Max(int a, int b) { return a > b ? a : b; }

CAABox2i::CAABox2i(const CVector2i& min, const CVector2i& max) : mMin(min), mMax(max) {}

CAABox2i::CAABox2i(int minX, int minY, int maxX, int maxY) : mMin(minX, minY), mMax(maxX, maxY) {}

CAABox2i::CAABox2i(CInputStream& in) : mMin(in), mMax(in) {}

void CAABox2i::PutTo(COutputStream& out) const {
  out.WriteInt32(mMin.GetX());
  out.WriteInt32(mMin.GetY());
  out.WriteInt32(mMax.GetX());
  out.WriteInt32(mMax.GetY());
}

void CAABox2i::AccumulateBounds(const CVector2i& point) {
  if (point.GetX() < mMin.GetX()) {
    mMin.SetX(point.GetX());
  }
  if (point.GetX() > mMax.GetX()) {
    mMax.SetX(point.GetX());
  }
  if (point.GetY() < mMin.GetY()) {
    mMin.SetY(point.GetY());
  }
  if (point.GetY() > mMax.GetY()) {
    mMax.SetY(point.GetY());
  }
}

void CAABox2i::AccumulateBounds(const CAABox2i& other) {
  AccumulateBounds(other.mMin);
  AccumulateBounds(other.mMax);
}

int CAABox2i::GetWidth() const { return mMax.GetX() - mMin.GetX(); }

int CAABox2i::GetHeight() const { return mMax.GetY() - mMin.GetY(); }

CVector2i CAABox2i::GetCenterPoint() const {
  return CVector2i((mMin.GetX() + mMax.GetX()) / 2, (mMin.GetY() + mMax.GetY()) / 2);
}

bool CAABox2i::Intersects(const CVector2i& point) const {
  return point.GetX() >= mMin.GetX() && point.GetX() < mMax.GetX() && point.GetY() >= mMin.GetY() &&
         point.GetY() < mMax.GetY();
}

bool CAABox2i::Intersects(const CAABox2i& other) const {
  return mMax.GetX() > other.mMin.GetX() && mMin.GetX() < other.mMax.GetX() &&
         mMax.GetY() > other.mMin.GetY() && mMin.GetY() < other.mMax.GetY();
}

CAABox2i CAABox2i::BuildInvertedBox() {
  return CAABox2i(0x7fffffff, 0x7fffffff, -0x7fffffff - 1, -0x7fffffff - 1);
}

CAABox2i CAABox2i::GetBooleanIntersection(const CAABox2i& a, const CAABox2i& b) {
  return CAABox2i(Max(a.mMin.GetX(), b.mMin.GetX()),
                  Max(a.mMin.GetY(), b.mMin.GetY()),
                  Min(a.mMax.GetX(), b.mMax.GetX()),
                  Min(a.mMax.GetY(), b.mMax.GetY()));
}

bool CAABox2i::Inside(const CAABox2i& other) const {
  return mMin.GetX() >= other.mMin.GetX() && mMin.GetY() >= other.mMin.GetY() &&
         mMax.GetX() <= other.mMax.GetX() && mMax.GetY() <= other.mMax.GetY();
}

bool CAABox2i::Invalid() const {
  return mMax.GetX() < mMin.GetX() || mMax.GetY() < mMin.GetY();
}

CAABox2i CAABox2i::MakePaddedAABox(const CVector2i& padding) const {
  return CAABox2i(mMin - padding, mMax + padding);
}
