#include "Kyoto/Math/CQuaternionD.hpp"

#include "Kyoto/Math/CMatrix3d.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4d.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

#include "libm.h"

static const double kMinSlerpDistance = 1.0 / 65536.0;
static const double kPrecision = 1.0 / 4611686018427387904.0; // 2 to the power of -62

CQuaternionD::CQuaternionD(CInputStream& in)
: mW(__builtin_bit_cast(double, in.ReadUint64())), mImaginary(in) {}

CQuaternionD::CQuaternionD(const CQuaternion& quat)
: mW(quat.GetScalar()), mImaginary(quat.GetVector()) {
  Normalize();
}

void CQuaternionD::Normalize() {
  const double scale = GetScaleToUnit();
  mW *= scale;
  mImaginary *= scale;
}

CQuaternionD CQuaternionD::AsNormalized() const {
  const double scale = GetScaleToUnit();
  return CQuaternionD(SAsIs(), mW * scale, mImaginary * scale);
}

CQuaternionD CQuaternionD::PrecisionFix() const {
  const CQuaternionD unit = AsNormalized();
  double v[4] = {unit.mW, unit.AxisX(), unit.AxisY(), unit.AxisZ()};
  for (int i = 0; i < 4; ++i) {
    if (1.0 - __builtin_fabs(v[i]) <= kPrecision) {
      const double only = v[i] < 0.0 ? -1.0 : 1.0;
      return CQuaternionD(SAsIs(), i == 0 ? only : 0.0,
                          CVector3d(i == 1 ? only : 0.0, i == 2 ? only : 0.0, i == 3 ? only : 0.0));
    }
  }

  int order[4]; // the largest first
  for (int i = 0; i < 4; ++i) {
    int at = 0;
    while (at < i && !(__builtin_fabs(v[i]) > __builtin_fabs(v[order[at]]))) {
      ++at;
    }
    for (int j = i; j > at; --j) {
      order[j] = order[j - 1];
    }
    order[at] = i;
  }

  double sum = 0.0;
  for (int i = 0; i < 3; ++i) {
    sum += v[order[i]] * v[order[i]];
    if (1.0 - sum < kPrecision) {
      for (int j = i + 1; j < 4; ++j) {
        v[order[j]] = 0.0;
      }
      break;
    }
  }
  return CQuaternionD(SAsIs(), v[0], CVector3d(v[1], v[2], v[3])).AsNormalized();
}

void CQuaternionD::PutTo(COutputStream& out) const {
  out.WriteUint64(__builtin_bit_cast(ulong, mW));
  out.WriteUint64(__builtin_bit_cast(ulong, AxisX()));
  out.WriteUint64(__builtin_bit_cast(ulong, AxisY()));
  out.WriteUint64(__builtin_bit_cast(ulong, AxisZ()));
}

// Always goes the short way round, and in a straight line when the two are close.
void CQuaternionD::Slerp(CQuaternionD& out, const CQuaternionD& a, const CQuaternionD& b,
                         double t) {
  const double dot =
      a.AxisX() * b.AxisX() + a.AxisY() * b.AxisY() + a.AxisZ() * b.AxisZ() + a.mW * b.mW;
  const double absDot = __builtin_fabs(dot);
  double scaleA;
  double scaleB;
  if (1.0 - absDot > kMinSlerpDistance) {
    const double angle = acos(absDot);
    const double sine = sin(angle);
    const double sineB = sin(angle * t);
    const double sineA = sin((1.0 - t) * angle);
    const double inverse = 1.0 / sine;
    scaleA = inverse * sineA;
    scaleB = sineB * inverse;
  } else {
    scaleA = 1.0 - t;
    scaleB = t;
  }
  scaleB = dot >= 0.0 ? scaleB : -scaleB;

  out = CQuaternionD(SAsIs(), scaleA * a.mW + scaleB * b.mW,
                     CVector3d(scaleA * a.AxisX() + scaleB * b.AxisX(),
                               scaleA * a.AxisY() + scaleB * b.AxisY(),
                               scaleA * a.AxisZ() + scaleB * b.AxisZ()));
  out.Normalize();
}

void CQuaternionD::Lerp(CQuaternionD& out, const CQuaternionD& a, const CQuaternionD& b, double t) {
  out.mW = a.mW + (b.mW - a.mW) * t;
  out.mImaginary = a.mImaginary + t * (b.mImaginary - a.mImaginary);
  out.Normalize();
}

void CQuaternionD::LerpLocal(CQuaternionD& out, const CQuaternionD& a, const CQuaternionD& b,
                             double t) {
  double w = b.mW;
  double x = b.AxisX();
  double y = b.AxisY();
  double z = b.AxisZ();
  if (a.mW * w + a.AxisX() * x + a.AxisY() * y + a.AxisZ() * z < 0.0) {
    w = -w;
    x = -x;
    y = -y;
    z = -z;
  }
  w = a.mW + (w - a.mW) * t;
  x = a.AxisX() + (x - a.AxisX()) * t;
  y = a.AxisY() + (y - a.AxisY()) * t;
  z = a.AxisZ() + (z - a.AxisZ()) * t;
  const double scale = CMath::InvSqrtD(z * z + (y * y + (x * x + w * w)));
  out = CQuaternionD(SAsIs(), scale * w, CVector3d(scale * x, scale * y, scale * z));
}

CMatrix3d CQuaternionD::BuildTransform() const {
  const double x2 = AxisX() + AxisX();
  const double y2 = AxisY() + AxisY();
  const double z2 = AxisZ() + AxisZ();
  const double wx = mW * x2;
  const double wy = mW * y2;
  const double wz = mW * z2;
  const double xx = AxisX() * x2;
  const double xy = x2 * AxisY();
  const double xz = x2 * AxisZ();
  const double yy = AxisY() * y2;
  const double yz = y2 * AxisZ();
  const double zz = AxisZ() * z2;
  return CMatrix3d(1.0 - yy - zz, xy - wz, xz + wy, //
                   xy + wz, 1.0 - xx - zz, yz - wx, //
                   xz - wy, wx + yz, 1.0 - xx - yy);
}

void CQuaternionD::BuildTransform4d(CTransform4d* out, const CVector3d& translation) const {
  const CMatrix3d m = BuildTransform();
  *out = CTransform4d(m.Get(0, 0), m.Get(0, 1), m.Get(0, 2), translation.GetX(), //
                      m.Get(1, 0), m.Get(1, 1), m.Get(1, 2), translation.GetY(), //
                      m.Get(2, 0), m.Get(2, 1), m.Get(2, 2), translation.GetZ());
}

CQuaternionD CQuaternionD::FromMatrix(const CMatrix3d& matrix) {
  static const int kNextAxis[3] = {1, 2, 0};

  const double magSquared = matrix.Get(0, 0) + 1.0 + matrix.Get(1, 1) + matrix.Get(2, 2);
  if (magSquared > 1.0) {
    const double root = CMath::SqrtD(magSquared);
    const double scale = 0.5 / root;
    return CQuaternionD(root * 0.5, scale * (matrix.Get(2, 1) - matrix.Get(1, 2)),
                        scale * (matrix.Get(0, 2) - matrix.Get(2, 0)),
                        scale * (matrix.Get(1, 0) - matrix.Get(0, 1)));
  }

  int i = matrix.Get(1, 1) > matrix.Get(0, 0) ? 1 : 0;
  if (matrix.Get(2, 2) > matrix.Get(i, i)) {
    i = 2;
  }
  const int j = kNextAxis[i];
  const int k = kNextAxis[j];
  const double root =
      CMath::SqrtD(matrix.Get(i, i) - (matrix.Get(j, j) + matrix.Get(k, k)) + 1.0);
  const double scale = 0.5 / root;
  double v[3];
  v[i] = root * 0.5;
  v[j] = scale * (matrix.Get(j, i) + matrix.Get(i, j));
  v[k] = scale * (matrix.Get(k, i) + matrix.Get(i, k));
  return CQuaternionD(scale * (matrix.Get(k, j) - matrix.Get(j, k)), v[0], v[1], v[2]);
}

CQuaternionD CQuaternionD::operator*(const CQuaternionD& other) const {
  const double w = other.mW;
  const double x = other.AxisX();
  const double y = other.AxisY();
  const double z = other.AxisZ();
  return CQuaternionD(mW * w - (AxisX() * x + AxisY() * y + AxisZ() * z),
                      (AxisY() * z - AxisZ() * y) + (x * mW + AxisX() * w),
                      (AxisZ() * x - AxisX() * z) + (y * mW + AxisY() * w),
                      (AxisX() * y - AxisY() * x) + (z * mW + AxisZ() * w));
}

CVector3d CQuaternionD::Transform(const CVector3d& v) const {
  const double scalar = CVector3d::Dot(mImaginary, v);
  const double x = AxisX();
  const double y = AxisY();
  const double z = AxisZ();
  const double outX = mW * v.GetX() + y * v.GetZ() - v.GetY() * z;
  const double outY = mW * v.GetY() + v.GetX() * z - v.GetZ() * x;
  const double outZ = mW * v.GetZ() + v.GetY() * x - v.GetX() * y;
  return CVector3d(scalar * x + mW * outX - z * outY + y * outZ,
                   z * outX + (scalar * y + mW * outY - x * outZ),
                   x * outY + (scalar * z + mW * outZ - y * outX));
}

CQuaternion CQuaternionD::AsQuaternion() const {
  return CQuaternion(float(mW), float(AxisX()), float(AxisY()), float(AxisZ()));
}

CVector3d CQuaternionD::GetLeftVector() const {
  const double y2 = AxisY() + AxisY();
  const double z2 = AxisZ() + AxisZ();
  return CVector3d(1.0 - AxisY() * y2 - AxisZ() * z2, y2 * AxisX() + mW * z2,
                   z2 * AxisX() - mW * y2);
}

CVector3d CQuaternionD::GetUpVector() const {
  const double x2 = AxisX() + AxisX();
  const double z2 = AxisZ() + AxisZ();
  return CVector3d(x2 * AxisY() - mW * z2, 1.0 - AxisX() * x2 - AxisZ() * z2,
                   mW * x2 + z2 * AxisY());
}

CVector3d CQuaternionD::GetForwardVector() const {
  const double x2 = AxisX() + AxisX();
  const double y2 = AxisY() + AxisY();
  return CVector3d(x2 * AxisZ() + mW * y2, y2 * AxisZ() - mW * x2,
                   1.0 - AxisX() * x2 - AxisY() * y2);
}
