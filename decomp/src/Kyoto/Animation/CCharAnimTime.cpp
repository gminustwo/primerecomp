#include "Kyoto/Animation/CCharAnimTime.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CCharAnimTime::CCharAnimTime(CInputStream& in) : mTime(in.ReadReal32()), mType(EType(in.ReadInt32())) {}

CCharAnimTime::CCharAnimTime(float time) : mTime(time), mType(time == 0.f ? kT_ZeroSteady : kT_NonZero) {}

bool CCharAnimTime::operator<(const CCharAnimTime& other) const {
  if (mType == kT_NonZero) {
    if (other.mType == kT_NonZero) {
      return mTime < other.mTime;
    }
    return other.EqualsZero() ? mTime < 0.f : other.mTime > 0.f;
  }
  if (EqualsZero()) {
    if (other.EqualsZero()) {
      return ZeroOrdering() < other.ZeroOrdering();
    }
    return other.mTime > 0.f;
  }
  if (other.mType == kT_Infinity) {
    return mTime < 0.f && other.mTime > 0.f;
  }
  return mTime < 0.f;
}

bool CCharAnimTime::EqualsZero() const {
  return mType == kT_ZeroIncreasing || mType == kT_ZeroSteady || mType == kT_ZeroDecreasing || mTime == 0.f;
}

bool CCharAnimTime::operator==(const CCharAnimTime& other) const {
  if (mType == kT_NonZero) {
    return other.mType == kT_NonZero && mTime == other.mTime;
  }
  if (EqualsZero()) {
    return other.EqualsZero() && ZeroOrdering() == other.ZeroOrdering();
  }
  return other.mType == kT_Infinity && mTime * other.mTime > 0.f;
}

bool CCharAnimTime::operator!=(const CCharAnimTime& other) const { return !(*this == other); }

bool CCharAnimTime::operator>(const CCharAnimTime& other) const { return !(*this == other) && !(*this < other); }

float CCharAnimTime::operator/(const CCharAnimTime& other) const {
  if (EqualsZero()) {
    return 0.f;
  }
  return mTime / other.mTime;
}

CCharAnimTime CCharAnimTime::operator/(float other) const {
  if (other == 0.f) {
    return NonNegative() ? NegativeInfinity() : Infinity(); // sic: the signs look swapped
  }
  if (EqualsZero()) {
    return ZeroSignScale(other);
  }
  return CCharAnimTime(mTime / other);
}

bool CCharAnimTime::NonNegative() const {
  if (mType == kT_ZeroIncreasing || mType == kT_ZeroSteady || mType == kT_ZeroDecreasing) {
    return mType != kT_ZeroDecreasing;
  }
  return mTime >= 0.f;
}

CCharAnimTime CCharAnimTime::operator*(const float& other) const {
  if (other == 0.f) {
    return ZeroFlat();
  }
  if (EqualsZero()) {
    return ZeroSignScale(other);
  }
  return CCharAnimTime(other * mTime);
}

CCharAnimTime CCharAnimTime::operator-(const CCharAnimTime& other) const {
  if (mType == kT_Infinity || other.mType == kT_Infinity) {
    if (mType == kT_Infinity && other.mType == kT_Infinity) {
      return other.mTime == mTime ? ZeroFlat() : *this;
    }
    return mType == kT_Infinity ? *this : CCharAnimTime(kT_Infinity, -other.mTime);
  }
  if (EqualsZero() && other.EqualsZero()) {
    return CCharAnimTime(ZeroTypeFromOrdering(ZeroOrdering() - other.ZeroOrdering()), 0.f);
  }
  return CCharAnimTime(mTime - other.mTime);
}

CCharAnimTime CCharAnimTime::operator+(const CCharAnimTime& other) const {
  if (mType == kT_Infinity || other.mType == kT_Infinity) {
    if (mType == kT_Infinity && other.mType == kT_Infinity) {
      return other.mTime == mTime ? *this : ZeroFlat();
    }
    return mType == kT_Infinity ? *this : other;
  }
  if (EqualsZero() && other.EqualsZero()) {
    int ordering = other.ZeroOrdering() + ZeroOrdering();
    if (ordering > 1) {
      ordering = 1;
    }
    return CCharAnimTime(ZeroTypeFromOrdering(ordering < -1 ? -1 : ordering), 0.f);
  }
  return CCharAnimTime(mTime + other.mTime);
}

const CCharAnimTime& CCharAnimTime::operator+=(const CCharAnimTime& other) { return *this = *this + other; }

const CCharAnimTime& CCharAnimTime::operator-=(const CCharAnimTime& other) { return *this = *this - other; }

bool CCharAnimTime::operator<=(const CCharAnimTime& other) const { return *this == other || *this < other; }

bool CCharAnimTime::operator>=(const CCharAnimTime& other) const { return *this == other || *this > other; }

bool CCharAnimTime::GreaterThanZero() const { return !EqualsZero() && mTime > 0.f; }

void CCharAnimTime::PutTo(COutputStream& out) const {
  out.WriteReal32(mTime);
  out.WriteUint32(uint(mType));
}
