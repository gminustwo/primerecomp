#include "Kyoto/Math/CQuaternion.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

#include "Simd.hpp"
#include "libm.h"

const CQuaternion CQuaternion::sNoRotation(1.f, 0.f, 0.f, 0.f);

static const float kPi = 3.1415927f;
static const float kTwoPi = 6.2831855f;
static const float kInvTwoPi = 0.15915494f;
static const float kMinArcMagSquared = 2.7415001e-07f;
static const float kMinFlatMagSquared = 0.0001f;
static const float kMaxSlerpDot = 0.9921875f;

static inline float ClampCosine(float v) { return CMath::FastMin(CMath::FastMax(-1.f, v), 1.f); }

CQuaternion::CQuaternion(CInputStream& in) : mW(in.ReadReal32()), mImaginary(in) {}

void CQuaternion::PutTo(COutputStream& out) const {
  out.WriteReal32(mW);
  mImaginary.PutTo(out);
}

template < typename TMatrix >
static inline CQuaternion QuaternionFromMatrix(const TMatrix& matrix) {
  static const int kNextAxis[3] = {1, 2, 0};

  const float trace = matrix.Get(0, 0) + matrix.Get(1, 1) + matrix.Get(2, 2);
  if (trace > 0.f) {
    const float magSquared = trace + 1.f;
    const float inverse = CMath::InvSqrtF(magSquared);
    const float scale = inverse * 0.5f;
    return CQuaternion(magSquared * inverse * 0.5f,
                       scale * (matrix.Get(2, 1) - matrix.Get(1, 2)),
                       scale * (matrix.Get(0, 2) - matrix.Get(2, 0)),
                       scale * (matrix.Get(1, 0) - matrix.Get(0, 1)));
  }

  int i = matrix.Get(1, 1) > matrix.Get(0, 0) ? 1 : 0;
  if (matrix.Get(2, 2) > matrix.Get(i, i)) {
    i = 2;
  }
  const int j = kNextAxis[i];
  const int k = kNextAxis[j];
  const float magSquared = matrix.Get(i, i) - (matrix.Get(j, j) + matrix.Get(k, k)) + 1.f;
  const float inverse = CMath::InvSqrtF(magSquared);
  const float scale = inverse * 0.5f;
  float v[3];
  v[i] = inverse * magSquared * 0.5f;
  v[j] = scale * (matrix.Get(j, i) + matrix.Get(i, j));
  v[k] = scale * (matrix.Get(k, i) + matrix.Get(i, k));
  return CQuaternion(scale * (matrix.Get(k, j) - matrix.Get(j, k)), v[0], v[1], v[2]);
}

CQuaternion CQuaternion::FromMatrix(const CMatrix3f& matrix) {
  return QuaternionFromMatrix(matrix);
}

CQuaternion CQuaternion::FromMatrix(const CTransform4f& matrix) {
  return QuaternionFromMatrix(matrix);
}

CMatrix3f CQuaternion::BuildTransform() const {
  const float x2 = 2.f * AxisX();
  const float y2 = 2.f * AxisY();
  const float z2 = 2.f * AxisZ();
  const float wx = mW * x2;
  const float wy = mW * y2;
  const float wz = mW * z2;
  const float xx = AxisX() * x2;
  const float xy = x2 * AxisY();
  const float xz = x2 * AxisZ();
  const float yy = AxisY() * y2;
  const float yz = y2 * AxisZ();
  const float zz = AxisZ() * z2;
  return CMatrix3f(1.f - yy - zz, xy - wz, xz + wy, //
                   xy + wz, 1.f - xx - zz, yz - wx, //
                   xz - wy, yz + wx, 1.f - xx - yy);
}

CVector3f CQuaternion::GetForwardVector() const {
  const float x2 = 2.f * AxisX();
  const float y2 = 2.f * AxisY();
  return CVector3f(x2 * AxisZ() + mW * y2, y2 * AxisZ() - mW * x2,
                   1.f - AxisX() * x2 - AxisY() * y2);
}

CVector3f CQuaternion::GetUpVector() const {
  const float x2 = 2.f * AxisX();
  const float z2 = 2.f * AxisZ();
  return CVector3f(x2 * AxisY() - mW * z2, 1.f - AxisX() * x2 - AxisZ() * z2,
                   mW * x2 + z2 * AxisY());
}

CVector3f CQuaternion::GetLeftVector() const {
  const float y2 = 2.f * AxisY();
  const float z2 = 2.f * AxisZ();
  return CVector3f(mW * mW + AxisX() * AxisX() - AxisZ() * AxisZ() - AxisY() * AxisY(),
                   AxisX() * y2 + mW * z2, AxisX() * z2 - mW * y2);
}

CTransform4f CQuaternion::BuildTransform4f() const {
  return BuildTransform4f(CVector3f(0.f, 0.f, 0.f));
}

CTransform4f CQuaternion::BuildTransform4f(const CVector3f& translation) const {
  return CTransform4f(BuildTransform(), translation);
}

CTransform4f CQuaternion::BuildTransform4f(const CVector3f& translation,
                                           const CVector3f& scale) const {
  const CMatrix3f rotation = BuildTransform();
  return CTransform4f::FromColumns(rotation.GetColumn(0) * scale.GetX(),
                                   rotation.GetColumn(1) * scale.GetY(),
                                   rotation.GetColumn(2) * scale.GetZ(), translation);
}

CQuaternion CQuaternion::BuildFromNonOrthogonal(const CMatrix3f& matrix, CVector3f* scale) {
  const float x = CMath::InvSqrtF(matrix.GetColumn(0).MagSquared());
  const float y = CMath::InvSqrtF(matrix.GetColumn(1).MagSquared());
  const float z = CMath::InvSqrtF(matrix.GetColumn(2).MagSquared());
  *scale = CVector3f(FastReciprocalF(x), FastReciprocalF(y), FastReciprocalF(z));
  CMatrix3f rotation = CMatrix3f::FromColumns(matrix.GetColumn(0) * x, matrix.GetColumn(1) * y,
                                              matrix.GetColumn(2) * z);
  rotation.FixOrthogonalIfNecessary();
  return FromMatrix(rotation);
}

// Always goes the short way round, and in a straight line when the two are close.
CQuaternion CQuaternion::Slerp(const CQuaternion& a, const CQuaternion& b, float t) {
  const float dot = Dot(a, b);
  const float absDot = __builtin_fabsf(dot);
  float scaleA = 1.f - t;
  float scaleB = t;
  if (absDot < kMaxSlerpDot) {
    const double angle = acos(double(absDot));
    const double sine = sin(angle);
    const float sineB = float(sin(angle * double(t)));
    const float sineA = float(sin(angle * double(scaleA)));
    const double inverse = 1.0 / sine;
    scaleA = float(inverse * double(sineA));
    scaleB = float(inverse * double(sineB));
  }
  scaleB = CMath::FastFSel(dot, scaleB, -scaleB);

  const CQuaternion sum(scaleA * a.mW + scaleB * b.mW,
                        a.mImaginary * scaleA + b.mImaginary * scaleB);
  const float scale = float(CMath::InvSqrtD(double(Dot(sum, sum))));
  return CQuaternion(sum.mW * scale, sum.mImaginary * scale);
}

CQuaternion CQuaternion::ShortestRotationArc(const CVector3f& from, const CVector3f& to) {
  if (!from.IsNormalizable() || !to.IsNormalizable()) {
    return sNoRotation;
  }

  const CVector3f fromUnit = from.AsNormalized();
  const CVector3f toUnit = to.AsNormalized();
  const CVector3f cross = CVector3f::Cross(fromUnit, toUnit);
  const float dot = CVector3f::Dot(fromUnit, toUnit);
  if (cross.MagSquared() < kMinArcMagSquared) {
    if (dot > 0.f || !cross.IsNormalizable()) {
      return sNoRotation;
    }
    return CQuaternion(0.f, cross.AsNormalized());
  }

  const float size = CMath::SqrtF((1.f + ClampCosine(dot)) * 2.f);
  return CQuaternion(size * 0.5f, cross * (1.f / size));
}

enum EArc { kArc_Normal, kArc_Same, kArc_Opposite };

static inline EArc GetArc(const CVector3f& from, const CVector3f& to) {
  const float dot = CVector3f::Dot(from, to);
  if (dot >= 0.9999985f) {
    return kArc_Same;
  }
  return !(dot > -0.99981f) ? kArc_Opposite : kArc_Normal;
}

// Any axis at a right angle will do for half a turn.
static inline CVector3f GetHalfTurnAxis(const CVector3f& from) {
  const CVector3f axis = CVector3f::Cross(from, CVector3f::skRightVector);
  if (axis.IsNormalizable()) {
    return axis;
  }
  return CVector3f::Cross(from, CVector3f::skUpVector);
}

CQuaternion CQuaternion::SafeShortestRotationArc(const CVector3f& from, const CVector3f& to) {
  switch (GetArc(from, to)) {
  case kArc_Opposite:
    return CQuaternion(0.f, CUnitVector3f(GetHalfTurnAxis(from)));
  case kArc_Same:
    return sNoRotation;
  default:
    return ShortestRotationArc(from, to);
  }
}

static inline float WrapAngle(float angle) {
  if (!(__builtin_fabsf(angle) <= kPi)) {
    angle += float(int(angle * kInvTwoPi)) * -kTwoPi;
    const float wrapped = CMath::FastFSel(-kPi - angle, angle + kTwoPi, angle);
    angle = CMath::FastFSel(angle - kPi, angle - kTwoPi, wrapped);
  }
  return angle;
}

static inline CQuaternion Turn(const CVector3f& axis, float angle) {
  const float half = angle * 0.5f;
  const float w = cosf(half);
  return CQuaternion(w, axis * sinf(half));
}

// Turns around Y first, then up or down, each by at most the given angle.
CQuaternion CQuaternion::LookAt(const CUnitVector3f& source, const CUnitVector3f& dest,
                                const CRelAngle& maxAngle) {
  const float max = maxAngle.AsRadians();
  const CVector3f flatSource(source.GetX(), 0.f, source.GetZ());
  const CVector3f flatDest(dest.GetX(), 0.f, dest.GetZ());
  const float sourceMag = flatSource.MagSquared();
  const float destMag = flatDest.MagSquared();
  CQuaternion yaw = sNoRotation;
  CVector3f horizontal = flatSource;
  if (destMag > kMinFlatMagSquared && sourceMag > kMinFlatMagSquared) {
    const float sourceAngle = atan2f(-flatSource.GetX(), flatSource.GetZ());
    const float destAngle = atan2f(-flatDest.GetX(), flatDest.GetZ());
    const float angle = WrapAngle(destAngle - sourceAngle);
    yaw = Turn(CVector3f::skUpVector, -CMath::FastMin(CMath::FastMax(-max, angle), max));
    horizontal = yaw.Transform(flatSource);
  } else if (sourceMag > kMinFlatMagSquared) {
    horizontal = flatSource;
  } else if (destMag > kMinFlatMagSquared) {
    horizontal = flatDest;
  } else {
    return sNoRotation;
  }

  const CVector3f axis = CVector3f::Cross(horizontal, CVector3f::skUpVector).AsNormalized();
  const float destAngle = acosf(ClampCosine(dest.GetY()));
  const float sourceAngle = acosf(ClampCosine(source.GetY()));
  const float angle = WrapAngle(destAngle - sourceAngle);
  return Multiply(Turn(axis, -CMath::FastMin(CMath::FastMax(-max, angle), max)), yaw);
}

CQuaternion CQuaternion::YawRotation(const CRelAngle& angle) {
  return Turn(CVector3f::skUpVector, angle.AsRadians());
}

CVector3f CQuaternion::Transform(const CVector3f& v) const {
  const float x = AxisX();
  const float y = AxisY();
  const float z = AxisZ();
  const float scalar = v.GetX() * x + v.GetY() * y + v.GetZ() * z;
  const float outX = v.GetZ() * y + v.GetX() * mW - v.GetY() * z;
  const float outY = v.GetX() * z + v.GetY() * mW - v.GetZ() * x;
  const float outZ = v.GetY() * x + v.GetZ() * mW - v.GetX() * y;
  return CVector3f(x * scalar + mW * outX - z * outY + y * outZ,
                   y * scalar + mW * outY - x * outZ + z * outX,
                   z * scalar + mW * outZ - y * outX + x * outY);
}

CQuaternion CQuaternion::AxisAngle(const CUnitVector3f& axis, const CRelAngle& angle) {
  return Turn(axis, angle.AsRadians());
}

bool CQuaternion::IsValidQuaternion(float epsilon) const {
  const double w = mW;
  const double x = AxisX();
  const double y = AxisY();
  const double z = AxisZ();
  return __builtin_fabsf(float(x * x + y * y + z * z + w * w) - 1.f) < epsilon;
}

CQuaternion CQuaternion::SlerpLocal(const CQuaternion& a, const CQuaternion& b, float t) {
  if (Dot(a, b) >= 0.f) {
    return Slerp(a, b, t);
  }
  return Slerp(a, CQuaternion(-b.mW, -b.mImaginary), t);
}

CRelAngle CQuaternion::AngleFrom(const CQuaternion& other) const {
  const float dot = CMath::FastMin(CMath::FastMax(Dot(*this, other), -1.f), 1.f);
  return CRelAngle::FromRadians(float(acos(double(dot))));
}

CQuaternion CQuaternion::BuildNormalized() const {
  const float scale = CMath::InvSqrtF(mW * mW + mImaginary.MagSquared());
  return CQuaternion(scale * mW, mImaginary * scale);
}

CVector3f CQuaternion::TransformInv(const CVector3f& v) const {
  const float x = AxisX();
  const float y = AxisY();
  const float z = AxisZ();
  const float scalar = v.GetX() * x + v.GetY() * y + v.GetZ() * z;
  const float outX = v.GetX() * mW - v.GetZ() * y + v.GetY() * z;
  const float outY = v.GetY() * mW - v.GetX() * z + v.GetZ() * x;
  const float outZ = v.GetZ() * mW - v.GetY() * x + v.GetX() * y;
  return CVector3f(x * scalar + mW * outX + z * outY - y * outZ,
                   y * scalar + mW * outY + x * outZ - z * outX,
                   z * scalar + mW * outZ + y * outX - x * outY);
}

CQuaternion CQuaternion::Lerp(const CQuaternion& a, const CQuaternion& b, float t) {
  const CQuaternion sum(a.mW + (b.mW - a.mW) * t,
                        a.mImaginary + (b.mImaginary - a.mImaginary) * t);
  const float scale = CMath::InvSqrtF(Dot(sum, sum));
  return CQuaternion(sum.mW * scale, sum.mImaginary * scale);
}

CQuaternion CQuaternion::LerpLocal(const CQuaternion& a, const CQuaternion& b, float t) {
  if (Dot(a, b) < 0.f) {
    return Lerp(a, CQuaternion(-b.mW, -b.mImaginary), t);
  }
  return Lerp(a, b, t);
}

CQuaternion CQuaternion::Multiply(const CQuaternion& a, const CQuaternion& b) {
  return CQuaternion(
      a.mW * b.mW - (a.AxisX() * b.AxisX() + a.AxisY() * b.AxisY() + a.AxisZ() * b.AxisZ()),
      a.AxisX() * b.mW + a.mW * b.AxisX() + a.AxisY() * b.AxisZ() - a.AxisZ() * b.AxisY(),
      a.AxisY() * b.mW + a.mW * b.AxisY() + a.AxisZ() * b.AxisX() - a.AxisX() * b.AxisZ(),
      a.AxisZ() * b.mW + a.mW * b.AxisZ() + a.AxisX() * b.AxisY() - a.AxisY() * b.AxisX());
}

// Of the two quaternions for the same rotation, the one with a positive scalar.
CQuaternion CQuaternion::MultiplyLocal(const CQuaternion& a, const CQuaternion& b) {
  const CQuaternion product = Multiply(a, b);
  const float sign = CMath::FastFSel(product.mW, 1.f, -1.f);
  return CQuaternion(product.mW * sign, product.mImaginary * sign);
}

CQuaternion CQuaternion::PitchRotation(const CRelAngle& angle) {
  return Turn(CVector3f::skLeftVector, angle.AsRadians());
}

CQuaternion CQuaternion::RollRotation(const CRelAngle& angle) {
  return Turn(CVector3f::skForwardVector, angle.AsRadians());
}

CQuaternion CQuaternion::ShortestRotationArcClamped(const CVector3f& from, const CVector3f& to,
                                                    const CRelAngle& maxAngle) {
  const CQuaternion arc = ShortestRotationArc(from, to);
  if (maxAngle.AsRadians() >= 2.f * acosf(arc.mW)) {
    return arc;
  }
  return AxisAngle(CUnitVector3f(arc.mImaginary), maxAngle);
}

CQuaternion CQuaternion::SafeShortestRotationArcClamped(const CVector3f& from, const CVector3f& to,
                                                        const CRelAngle& maxAngle) {
  switch (GetArc(from, to)) {
  case kArc_Opposite: {
    const CVector3f axis = GetHalfTurnAxis(from);
    static const CRelAngle kHalfTurn = CRelAngle::FromRadians(kPi);
    const float max = maxAngle.AsRadians();
    const float angle = max > kHalfTurn.AsRadians() ? kHalfTurn.AsRadians() : max;
    return AxisAngle(CUnitVector3f(axis), CRelAngle::FromRadians(angle));
  }
  case kArc_Same:
    return sNoRotation;
  default:
    return ShortestRotationArcClamped(from, to, maxAngle);
  }
}
