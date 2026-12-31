#include "Kyoto/Math/CVector3f.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "libm.h"

#include "Simd.hpp"

const CVector3f CVector3f::skZeroVector(0.f, 0.f, 0.f);
const CVector3f CVector3f::skUpVector(0.f, 1.f, 0.f);
const CVector3f CVector3f::skDownVector(0.f, -1.f, 0.f);
const CVector3f CVector3f::skLeftVector(1.f, 0.f, 0.f);
const CVector3f CVector3f::skRightVector(-1.f, 0.f, 0.f);
const CVector3f CVector3f::skForwardVector(0.f, 0.f, 1.f);
const CVector3f CVector3f::skBackVector(0.f, 0.f, -1.f);
const CVector3f CVector3f::skOneVector(1.f, 1.f, 1.f);
const float CVector3f::skMinNormalizableMagnitude = 1e-14f;
const float CVector3f::skMaxMagnitudeErrorAfterNormalize = 1e-5f;

// The magnitude squared is in both lanes.
struct SMagnitude {
  float32x4_t v;
  float32x2_t squared;
  float32x2_t inverse;

  inline SMagnitude(const CVector3f& vec) {
    v = vcombine_f32(vld1_f32(vec.GetPtr()), vcreate_f32(__builtin_bit_cast(uint, vec.GetZ())));
    const float32x2_t xy = vget_low_f32(v);
    const float32x2_t zw = vget_high_f32(v);
    squared = vadd_f32(vmul_f32(zw, zw), vmul_f32(xy, xy));
    squared = vpadd_f32(squared, squared);
    inverse = vrsqrte_f32(squared);
    inverse = vmul_f32(inverse, vrsqrts_f32(squared, vmul_f32(inverse, inverse)));
    inverse = vmul_f32(inverse, vrsqrts_f32(squared, vmul_f32(inverse, inverse)));
  }

  inline CVector3f Normalized() const {
    const float32x4_t n = vmulxq_lane_f32(v, inverse, 0);
    return CVector3f(vgetq_lane_f32(n, 0), vgetq_lane_f32(n, 1), vgetq_lane_f32(n, 2));
  }
  inline float Magnitude() const { return vget_lane_f32(vmul_f32(squared, inverse), 0); }
};

CVector3f::CVector3f(CInputStream& in)
: mX(in.ReadReal32()), mY(in.ReadReal32()), mZ(in.ReadReal32()) {}

void CVector3f::PutTo(COutputStream& out) const {
  out.WriteReal32(mX);
  out.WriteReal32(mY);
  out.WriteReal32(mZ);
}

// Turns a by the angle towards b.
CVector3f CVector3f::Slerp(const CVector3f& a, const CVector3f& b, const CRelAngle& angle) {
  CVector3f axis = Cross(a, b);
  if (!axis.IsNormalizable()) {
    return a;
  }
  CVector3f side = Cross(axis.AsNormalized(), a);
  return a * cosf(angle.AsRadians()) + side * sinf(angle.AsRadians());
}

bool CVector3f::IsNormalizable() const {
  if (!CMath::IsFinite(mX)) {
    return false;
  }
  if (!CMath::IsFinite(mY)) {
    return false;
  }
  if (!CMath::IsFinite(mZ)) {
    return false;
  }
  return MagSquared() >= skMinNormalizableMagnitude * skMinNormalizableMagnitude;
}

void CVector3f::Normalize() { *this = AsNormalized(); }

float CVector3f::NormalizeWithMagnitude() {
  const SMagnitude magnitude(*this);
  *this = magnitude.Normalized();
  return magnitude.Magnitude();
}

float CVector3f::NormalizeOrZeroWithMagnitude() {
  if (!IsNormalizable()) {
    *this = CVector3f(0.f, 0.f, 0.f);
    return 0.f;
  }
  return NormalizeWithMagnitude();
}

float CVector3f::Magnitude() const { return CMath::SqrtF(MagSquared()); }

CVector3f CVector3f::AsNormalized() const { return SMagnitude(*this).Normalized(); }

float CVector3f::GetAngleDiff(const CVector3f& a, const CVector3f& b) {
  float magA = a.Magnitude();
  float magB = b.Magnitude();
  if (magA > __FLT_EPSILON__ && magB > __FLT_EPSILON__) {
    return float(acos(CMath::Clamp(-1.f, Dot(a, b) / (magA * magB), 1.f)));
  }
  return 0.f;
}

bool CVector3f::IsAngleBetweenLessThan(const CVector3f& a, const CVector3f& b,
                                       const CRelAngle& angle) {
  if (angle.AsRadians() > CMath::skPi) {
    return true;
  }
  return IsAngleBetweenLessThanUsingCos(a, b, CMath::FastCosR(angle.AsRadians()));
}

bool CVector3f::IsAngleBetweenLessThanUsingCos(const CVector3f& a, const CVector3f& b,
                                               float cosAngle) {
  return CMath::SignedSquare(Dot(a, b)) >
         CMath::SignedSquare(cosAngle) * a.MagSquared() * b.MagSquared();
}

bool CVector3f::IsEqualTo(const CVector3f& other, float epsilon) const {
  return __builtin_fabsf(mX - other.mX) <= epsilon && __builtin_fabsf(mY - other.mY) <= epsilon &&
         __builtin_fabsf(mZ - other.mZ) <= epsilon;
}

bool CVector3f::IsLessThan(const CVector3f& other, float epsilon) const {
  return mX < other.mX + epsilon && mY < other.mY + epsilon && mZ < other.mZ + epsilon;
}

// Bit 0: |x| < |y|, bit 1: |y| < |z|, bit 2: |x| < |z|.
static inline uint CompareMagnitudes(const CVector3f& v) {
  float x = __builtin_fabsf(v.GetX());
  float y = __builtin_fabsf(v.GetY());
  float z = __builtin_fabsf(v.GetZ());
  return uint(x < y) | uint(y < z) << 1 | uint(x < z) << 2;
}

static const int kLargestDim[8] = {0, 1, 0, 2, 1, 1, 2, 2};
static const int kSmallestDim[8] = {2, 2, 1, 2, 2, 0, 1, 0};

int CVector3f::GetLargestMagnitudeDim() const { return kLargestDim[CompareMagnitudes(*this)]; }

int CVector3f::GetSmallestMagnitudeDim() const { return kSmallestDim[CompareMagnitudes(*this)]; }

void CVector3f::NormalizeOrZero() {
  if (IsNormalizable()) {
    Normalize();
  } else {
    *this = CVector3f(0.f, 0.f, 0.f);
  }
}

CVector3f CVector3f::AsNormalizedOrZero() const {
  if (!IsNormalizable()) {
    return CVector3f(0.f, 0.f, 0.f);
  }
  return AsNormalized();
}

static const double kScaleSteps = 1048576.0;
static const double kScaleStep = 1.0 / kScaleSteps;

static inline float RoundScale(double v) {
  return float(__builtin_floor(v * kScaleSteps + 0.5) * kScaleStep);
}

CVector3f CVector3f::FixPrecisionScaleError(const CVector3f& scale) {
  double x = scale.mX;
  double y = scale.mY;
  double z = scale.mZ;
  double difference = double(__builtin_fabsf(scale.mX - scale.mY)) +
                      double(__builtin_fabsf(scale.mX - scale.mZ)) +
                      double(__builtin_fabsf(scale.mY - scale.mZ));
  double average =
      (__builtin_fabs(x) + __builtin_fabs(y) + __builtin_fabs(z)) * (1.0 / 3.0);
  if (difference == 0.0 || difference < average * kScaleStep) {
    float uniform = RoundScale(average);
    return CVector3f(uniform, uniform, uniform);
  }
  return CVector3f(RoundScale(x), RoundScale(y), RoundScale(z));
}
