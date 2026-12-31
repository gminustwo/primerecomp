#include "Kyoto/Math/CAABox2f.hpp"

static const float kLargestFloat = 3.4028235e+38f;

CAABox2f::CAABox2f(const CVector2f& min, const CVector2f& max) : mMin(min), mMax(max) {}

CAABox2f::CAABox2f(float minX, float minY, float maxX, float maxY)
: mMin(minX, minY), mMax(maxX, maxY) {}

void CAABox2f::AccumulateBounds(const CVector2f& point) {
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

void CAABox2f::AccumulateBounds(const CAABox2f& other) {
  AccumulateBounds(other.mMin);
  AccumulateBounds(other.mMax);
}

float CAABox2f::GetWidth() const { return mMax.GetX() - mMin.GetX(); }

float CAABox2f::GetHeight() const { return mMax.GetY() - mMin.GetY(); }

CVector2f CAABox2f::GetCenter() const {
  return CVector2f(mMin.GetX() + mMax.GetX(), mMin.GetY() + mMax.GetY()) * 0.5f;
}

bool CAABox2f::Intersects(const CVector2f& point) const {
  if (!(point.GetX() >= mMin.GetX())) {
    return false;
  }
  if (!(point.GetX() <= mMax.GetX())) {
    return false;
  }
  if (!(point.GetY() >= mMin.GetY())) {
    return false;
  }
  return point.GetY() <= mMax.GetY();
}

bool CAABox2f::Intersects(const CAABox2f& other) const {
  return !(mMax.GetX() <= other.mMin.GetX()) && !(mMin.GetX() >= other.mMax.GetX()) &&
         !(mMax.GetY() <= other.mMin.GetY()) && !(mMin.GetY() >= other.mMax.GetY());
}

CAABox2f CAABox2f::BuildInvertedBox() {
  return CAABox2f(kLargestFloat, kLargestFloat, -kLargestFloat, -kLargestFloat);
}

CAABox2f CAABox2f::GetAABoxForCorner(int corner) const {
  const CVector2f center =
      CVector2f(mMin.GetX() + mMax.GetX(), mMin.GetY() + mMax.GetY()) / 2.f;
  switch (corner) {
  case 0:
    return CAABox2f(mMin.GetX(), mMin.GetY(), center.GetX(), center.GetY());
  case 1:
    return CAABox2f(center.GetX(), mMin.GetY(), mMax.GetX(), center.GetY());
  case 2:
    return CAABox2f(mMin.GetX(), center.GetY(), center.GetX(), mMax.GetY());
  default:
    return CAABox2f(center.GetX(), center.GetY(), mMax.GetX(), mMax.GetY());
  }
}

bool CAABox2f::Inside(const CAABox2f& other) const {
  if (!(mMin.GetX() >= other.mMin.GetX())) {
    return false;
  }
  if (!(mMin.GetY() >= other.mMin.GetY())) {
    return false;
  }
  if (!(mMax.GetX() <= other.mMax.GetX())) {
    return false;
  }
  return mMax.GetY() <= other.mMax.GetY();
}
