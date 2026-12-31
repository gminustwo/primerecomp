#include "Kyoto/Math/CVector3i.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector3f.hpp"

const CVector3i CVector3i::skZeroVector(0, 0, 0);
const CVector3i CVector3i::skUpVector(0, 0, 1);
const CVector3i CVector3i::skDownVector(0, 0, -1);
const CVector3i CVector3i::skLeftVector(-1, 0, 0);
const CVector3i CVector3i::skRightVector(1, 0, 0);
const CVector3i CVector3i::skForwardVector(0, 1, 0);
const CVector3i CVector3i::skBackVector(0, -1, 0);
const CVector3i CVector3i::skOneVector(1, 1, 1);

CVector3i CVector3i::FromXYZ(int x, int y, int z) { return CVector3i(x, y, z); }

CVector3i CVector3i::FromRightForwardUp(int right, int forward, int up) {
  return CVector3i(right, forward, up);
}

CVector3i::CVector3i(const CVector3f& v)
: mX(int(v.GetX())), mY(int(v.GetY())), mZ(int(v.GetZ())) {}

CVector3i& CVector3i::operator+=(const CVector3i& other) {
  mX += other.mX;
  mY += other.mY;
  mZ += other.mZ;
  return *this;
}

CVector3i& CVector3i::operator-=(const CVector3i& other) {
  mX -= other.mX;
  mY -= other.mY;
  mZ -= other.mZ;
  return *this;
}

CVector3i& CVector3i::operator*=(int s) {
  mX *= s;
  mY *= s;
  mZ *= s;
  return *this;
}

CVector3i& CVector3i::operator/=(int s) {
  mX /= s;
  mY /= s;
  mZ /= s;
  return *this;
}

int CVector3i::Magnitude() const { return CMath::SqrtI(MagSquared()); }

int CVector3i::MagSquared() const { return mX * mX + mY * mY + mZ * mZ; }

CVector2i CVector3i::DropUp() const { return CVector2i(mX, mY); }

int CVector3i::Dot(const CVector3i& a, const CVector3i& b) { return a.mX * b.mX + a.mY * b.mY + a.mZ * b.mZ; }

CVector3i CVector3i::Cross(const CVector3i& a, const CVector3i& b) {
  return CVector3i(a.mY * b.mZ - a.mZ * b.mY, a.mZ * b.mX - a.mX * b.mZ,
                   a.mX * b.mY - a.mY * b.mX);
}

CVector3i operator+(const CVector3i& a, const CVector3i& b) {
  return CVector3i(a.GetX() + b.GetX(), a.GetY() + b.GetY(), a.GetZ() + b.GetZ());
}

CVector3i operator-(const CVector3i& a, const CVector3i& b) {
  return CVector3i(a.GetX() - b.GetX(), a.GetY() - b.GetY(), a.GetZ() - b.GetZ());
}

bool operator==(const CVector3i& a, const CVector3i& b) {
  return a.GetX() == b.GetX() && a.GetY() == b.GetY() && a.GetZ() == b.GetZ();
}

bool operator!=(const CVector3i& a, const CVector3i& b) {
  return a.GetX() != b.GetX() || a.GetY() != b.GetY() || a.GetZ() != b.GetZ();
}

CVector3i operator*(const CVector3i& a, int s) { return CVector3i(a.GetX() * s, a.GetY() * s, a.GetZ() * s); }

CVector3i operator*(int s, const CVector3i& a) { return CVector3i(a.GetX() * s, a.GetY() * s, a.GetZ() * s); }

CVector3i operator/(const CVector3i& a, int s) { return CVector3i(a.GetX() / s, a.GetY() / s, a.GetZ() / s); }

CVector3i::CVector3i(int x, int y, int z) : mX(x), mY(y), mZ(z) {}
