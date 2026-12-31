#include "Kyoto/Math/CVector2i.hpp"

#include "Kyoto/Math/CMath.hpp"

const CVector2i CVector2i::skZeroVector(0, 0);
const CVector2i CVector2i::skOneVector(1, 1);

CVector2i& CVector2i::operator+=(const CVector2i& other) {
  mX += other.mX;
  mY += other.mY;
  return *this;
}

CVector2i& CVector2i::operator-=(const CVector2i& other) {
  mX -= other.mX;
  mY -= other.mY;
  return *this;
}

CVector2i& CVector2i::operator*=(int s) {
  mX *= s;
  mY *= s;
  return *this;
}

CVector2i& CVector2i::operator/=(int s) {
  mX /= s;
  mY /= s;
  return *this;
}

int CVector2i::Magnitude() const { return CMath::SqrtI(MagSquared()); }

int CVector2i::MagSquared() const { return mX * mX + mY * mY; }

int CVector2i::Dot(const CVector2i& a, const CVector2i& b) { return a.mX * b.mX + a.mY * b.mY; }

int CVector2i::Cross(const CVector2i& a, const CVector2i& b) { return a.mX * b.mY - a.mY * b.mX; }

CVector2i operator+(const CVector2i& a, const CVector2i& b) {
  return CVector2i(a.GetX() + b.GetX(), a.GetY() + b.GetY());
}

CVector2i operator-(const CVector2i& a, const CVector2i& b) {
  return CVector2i(a.GetX() - b.GetX(), a.GetY() - b.GetY());
}

bool operator==(const CVector2i& a, const CVector2i& b) {
  return a.GetX() == b.GetX() && a.GetY() == b.GetY();
}

bool operator!=(const CVector2i& a, const CVector2i& b) {
  return a.GetX() != b.GetX() || a.GetY() != b.GetY();
}

CVector2i operator*(const CVector2i& a, int s) { return CVector2i(a.GetX() * s, a.GetY() * s); }

CVector2i operator*(int s, const CVector2i& a) { return CVector2i(a.GetX() * s, a.GetY() * s); }

CVector2i operator/(const CVector2i& a, int s) { return CVector2i(a.GetX() / s, a.GetY() / s); }

CVector2i operator-(const CVector2i& a) { return CVector2i(-a.GetX(), -a.GetY()); }
