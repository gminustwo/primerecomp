#include "MetroidPrime/CEulerAngles.hpp"

#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3d.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4d.hpp"
#include "Kyoto/Math/CTransform4f.hpp"

#include "libm.h"

static const float kPi = 3.1415927f;
static const float kTwoPi = 6.2831855f;
static const float kHalfPi = 1.5707964f;
static const float kInvTwoPi = 0.15915494f;

const CEulerAngles CEulerAngles::skIdentity(CRelAngle::FromRadians(0.f),
                                            CRelAngle::FromRadians(0.f),
                                            CRelAngle::FromRadians(0.f), kRO_PitchYawRoll);
const float CEulerAngles::skEpsilon = 0.005f;

static const float kMinAngle = 1e-05f;

static inline CRelAngle ArcTangent(float y, float x) {
  return CRelAngle::FromRadians(float(atan2(double(y), double(x))));
}

CEulerAngles CEulerAngles::FromXYZ(CRelAngle x, CRelAngle y, CRelAngle z, ERotationOrder order) {
  return CEulerAngles(x, z, y, order);
}

CEulerAngles CEulerAngles::FromPitchRollYaw(CRelAngle pitch, CRelAngle roll, CRelAngle yaw,
                                            ERotationOrder order) {
  return CEulerAngles(pitch, roll, yaw, order);
}

CEulerAngles CEulerAngles::FromAxisAngle(const CAxisAngle& axisAngle, ENormalize normalize) {
  return FromQuaternion(CAxisAngle::ToQuaternion(axisAngle), normalize);
}

CEulerAngles CEulerAngles::FromQuaternion(const CQuaternion& quat, ENormalize normalize) {
  const float w = quat.GetScalar();
  const float x = quat.AxisX();
  const float y = quat.AxisY();
  const float z = quat.AxisZ();
  const float magSquared = x * x + y * y + z * z + w * w;
  const float scale = magSquared > 0.f ? 2.f / magSquared : 0.f;
  const float sx = x * scale;
  const float sy = y * scale;
  const float sz = z * scale;
  const float wx = w * sx;
  const float wy = w * sy;
  const float wz = w * sz;
  const float xx = x * sx;
  const float xy = x * sy;
  const float xz = x * sz;
  const float yy = y * sy;
  const float yz = y * sz;
  const float zz = z * sz;
  return FromMatrix3f(CMatrix3f(1.f - (yy + zz), xy - wz, xz + wy, //
                                xy + wz, 1.f - (xx + zz), yz - wx, //
                                xz - wy, yz + wx, 1.f - (xx + yy)),
                      normalize);
}

CEulerAngles CEulerAngles::FromTransform4f(const CTransform4f& xf, ENormalize normalize) {
  return FromMatrix3f(xf.BuildMatrix3f(), normalize);
}

// The sines and cosines, both times the same factor, of a matrix' angles.
struct SAngleParts {
  float mPitchSine;
  float mPitchCosine;
  float mYawSine;
  float mYawCosine;
  float mRollSine;
  float mRollCosine;

  inline SAngleParts(const CMatrix3f& matrix, bool normalize) {
    mRollSine = matrix.Get(1, 0);
    mRollCosine = matrix.Get(0, 0);
    mYawSine = -matrix.Get(2, 0);
    mYawCosine = CMath::SqrtF(mRollSine * mRollSine + mRollCosine * mRollCosine);
    if (__builtin_fabsf(mYawCosine) < kMinAngle) {
      // Looking straight along X: roll and pitch turn around the same axis, so roll is 0.
      mPitchSine = -matrix.Get(1, 2);
      mPitchCosine = matrix.Get(1, 1);
      mRollSine = 0.f;
      mRollCosine = 1.f;
    } else {
      mPitchSine = matrix.Get(2, 1);
      mPitchCosine = matrix.Get(2, 2);
    }
    if (normalize && mPitchCosine < 0.f) {
      mPitchSine = -mPitchSine;
      mPitchCosine = -mPitchCosine;
      mYawCosine = -mYawCosine;
      mRollSine = -mRollSine;
      mRollCosine = -mRollCosine;
    }
  }
};

// Not inlined in the game. This compiler would, right at its limit.
[[gnu::noinline]] CEulerAngles CEulerAngles::FromMatrix3f(const CMatrix3f& matrix,
                                                          ENormalize normalize) {
  const SAngleParts parts(matrix, normalize == kN_Yes);
  const CRelAngle pitch = ArcTangent(parts.mPitchSine, parts.mPitchCosine);
  const CRelAngle yaw = ArcTangent(parts.mYawSine, parts.mYawCosine);
  const CRelAngle roll = ArcTangent(parts.mRollSine, parts.mRollCosine);
  return CEulerAngles(pitch, roll, yaw, kRO_PitchYawRoll);
}

CRelAngle CEulerAngles::GetRoll_FromTransform4f(const CTransform4f& xf, ENormalize normalize) {
  const SAngleParts parts(xf.BuildMatrix3f(), normalize == kN_Yes);
  return ArcTangent(parts.mRollSine, parts.mRollCosine);
}

CRelAngle CEulerAngles::GetPitch_FromTransform4f(const CTransform4f& xf, ENormalize normalize) {
  const SAngleParts parts(xf.BuildMatrix3f(), normalize == kN_Yes);
  return ArcTangent(parts.mPitchSine, parts.mPitchCosine);
}

CRelAngle CEulerAngles::GetYaw_FromTransform4f(const CTransform4f& xf, ENormalize normalize) {
  const SAngleParts parts(xf.BuildMatrix3f(), normalize == kN_Yes);
  return ArcTangent(parts.mYawSine, parts.mYawCosine);
}

CMatrix3f CEulerAngles::ToMatrix3f(const CEulerAngles& angles) {
  const float cx = cosf(angles.mPitch.AsRadians());
  const float sx = sinf(angles.mPitch.AsRadians());
  const float cy = cosf(angles.mYaw.AsRadians());
  const float sy = sinf(angles.mYaw.AsRadians());
  const float cz = cosf(angles.mRoll.AsRadians());
  const float sz = sinf(angles.mRoll.AsRadians());
  if (angles.mOrder != kRO_PitchYawRoll) {
    return CMatrix3f(cy * cz, sx * sy - cx * (cy * sz), cx * sy + sx * (cy * sz), //
                     sz, cx * cz, cz * -sx,                                       //
                     sy * -cz, sx * cy + cx * (sy * sz), cx * cy - sx * (sy * sz));
  }
  return CMatrix3f(cy * cz, cz * (sx * sy) - cx * sz, cz * (cx * sy) + sx * sz, //
                   cy * sz, cx * cz + sx * sy * sz, cx * sy * sz - sx * cz,     //
                   -sy, sx * cy, cx * cy);
}

CMatrix3d CEulerAngles::ToMatrix3d(const CEulerAngles& angles) {
  const double pitch = angles.mPitch.AsRadians();
  const double yaw = angles.mYaw.AsRadians();
  const double roll = angles.mRoll.AsRadians();
  const double cx = cos(pitch);
  const double sx = sin(pitch);
  const double cy = cos(yaw);
  const double sy = sin(yaw);
  const double cz = cos(roll);
  const double sz = sin(roll);
  if (angles.mOrder != kRO_PitchYawRoll) {
    return CMatrix3d(cy * cz, sx * sy - cx * (cy * sz), cx * sy + sx * (cy * sz), //
                     sz, cx * cz, cz * -sx,                                       //
                     sy * -cz, sx * cy + cx * (sy * sz), cx * cy - sx * (sy * sz));
  }
  return CMatrix3d(cy * cz, cz * (sx * sy) - cx * sz, cz * (cx * sy) + sx * sz, //
                   cy * sz, cx * cz + sx * sy * sz, cx * sy * sz - sx * cz,     //
                   -sy, sx * cy, cx * cy);
}

CTransform4f CEulerAngles::ToTransform4f(const CEulerAngles& angles,
                                         const CVector3f& translation) {
  return CTransform4f(ToMatrix3f(angles), translation);
}

CTransform4d CEulerAngles::ToTransform4d(const CEulerAngles& angles,
                                         const CVector3d& translation) {
  const CMatrix3d rotation = ToMatrix3d(angles);
  return CTransform4d(
      rotation.Get(0, 0), rotation.Get(0, 1), rotation.Get(0, 2), translation.GetX(), //
      rotation.Get(1, 0), rotation.Get(1, 1), rotation.Get(1, 2), translation.GetY(), //
      rotation.Get(2, 0), rotation.Get(2, 1), rotation.Get(2, 2), translation.GetZ());
}

// With kRO_PitchRollYaw the game swaps the two angles, not the two turns, so the result is not
// the rotation that ToMatrix3f gives.
CQuaternion CEulerAngles::ToQuaternion(const CEulerAngles& angles) {
  const CRelAngle yaw = angles.mYaw;
  const CRelAngle roll = angles.mRoll;
  const CRelAngle pitch = angles.mPitch;
  const bool swapped = angles.mOrder != kRO_PitchYawRoll;
  const CQuaternion first = CQuaternion::RollRotation(swapped ? yaw : roll);
  const CQuaternion second = CQuaternion::YawRotation(swapped ? roll : yaw);
  return CQuaternion::Multiply(CQuaternion::Multiply(first, second),
                               CQuaternion::PitchRotation(pitch));
}

CAxisAngle CEulerAngles::ToAxisAngle(const CEulerAngles& angles) {
  // With one angle the axis is known.
  CVector3f axis = CVector3f::skZeroVector;
  uint count = 0;
  if (!(__builtin_fabsf(angles.mYaw.AsRadians()) < kMinAngle)) {
    axis = CVector3f::skUpVector * angles.mYaw.AsRadians();
    ++count;
  }
  if (!(__builtin_fabsf(angles.mRoll.AsRadians()) < kMinAngle)) {
    axis = CVector3f::skForwardVector * angles.mRoll.AsRadians();
    ++count;
  }
  if (!(__builtin_fabsf(angles.mPitch.AsRadians()) < kMinAngle)) {
    axis = CVector3f::skLeftVector * angles.mPitch.AsRadians();
    ++count;
  }
  if (count < 2) {
    return CAxisAngle(axis);
  }
  return CAxisAngle::FromQuaternion(ToQuaternion(angles));
}

CEulerAngles& CEulerAngles::Normalize() {
  *this = AsNormalized();
  return *this;
}

// To -pi up to pi.
static inline float WrapAngle(float angle) {
  angle += float(int(angle * kInvTwoPi)) * -kTwoPi;
  if (angle >= kPi) {
    return angle - kTwoPi;
  }
  return angle < -kPi ? angle + kTwoPi : angle;
}

// Keeps the pitch within a quarter turn by going the other way round.
CEulerAngles CEulerAngles::AsNormalized() const {
  float pitch = WrapAngle(mPitch.AsRadians());
  float roll = mRoll.AsRadians();
  float yaw = mYaw.AsRadians();
  const bool tooHigh = pitch > kHalfPi;
  if (tooHigh || pitch < -kHalfPi) {
    pitch = tooHigh ? pitch - kPi : pitch + kPi;
    if (mOrder != kRO_PitchYawRoll) {
      roll = kPi - roll;
      yaw += kPi;
    } else {
      yaw = kPi - yaw;
      roll += kPi;
    }
  }
  return CEulerAngles(CRelAngle::FromRadians(pitch), CRelAngle::FromRadians(WrapAngle(roll)),
                      CRelAngle::FromRadians(WrapAngle(yaw)),
                      mOrder != kRO_PitchYawRoll ? kRO_PitchRollYaw : kRO_PitchYawRoll);
}

// To 0 up to two pi.
static inline CRelAngle ClampAngle(CRelAngle angle) {
  const float radians = angle.AsRadians();
  const float clamped = radians - float(int(radians * kInvTwoPi)) * kTwoPi;
  return CRelAngle::FromRadians(clamped < 0.f ? clamped + kTwoPi : clamped);
}

void CEulerAngles::Clamp() {
  mPitch = ClampAngle(mPitch);
  mYaw = ClampAngle(mYaw);
  mRoll = ClampAngle(mRoll);
}

static inline void ClampAngleToRange(CRelAngle& angle, float min, float max) {
  const float range = max - min;
  while (angle.AsRadians() < min) {
    angle = CRelAngle::FromRadians(range + angle.AsRadians());
  }
  while (angle.AsRadians() > max) {
    angle = CRelAngle::FromRadians(angle.AsRadians() - range);
  }
}

void CEulerAngles::ClampToRange(float min, float max) {
  ClampAngleToRange(mPitch, min, max);
  ClampAngleToRange(mYaw, min, max);
  ClampAngleToRange(mRoll, min, max);
}

CEulerAngles& CEulerAngles::operator+=(const CEulerAngles& other) {
  mRoll = CRelAngle::FromRadians(mRoll.AsRadians() + other.mRoll.AsRadians());
  mPitch = CRelAngle::FromRadians(mPitch.AsRadians() + other.mPitch.AsRadians());
  mYaw = CRelAngle::FromRadians(mYaw.AsRadians() + other.mYaw.AsRadians());
  return *this;
}

CEulerAngles& CEulerAngles::operator-=(const CEulerAngles& other) {
  mRoll = CRelAngle::FromRadians(mRoll.AsRadians() - other.mRoll.AsRadians());
  mPitch = CRelAngle::FromRadians(mPitch.AsRadians() - other.mPitch.AsRadians());
  mYaw = CRelAngle::FromRadians(mYaw.AsRadians() - other.mYaw.AsRadians());
  return *this;
}

CEulerAngles CEulerAngles::Lerp(const CEulerAngles& a, const CEulerAngles& b, float t) {
  const float s = 1.f - t;
  return CEulerAngles(
      CRelAngle::FromRadians(s * a.mPitch.AsRadians() + b.mPitch.AsRadians() * t),
      CRelAngle::FromRadians(s * a.mRoll.AsRadians() + b.mRoll.AsRadians() * t),
      CRelAngle::FromRadians(s * a.mYaw.AsRadians() + b.mYaw.AsRadians() * t), a.mOrder);
}

bool close_enough(const CEulerAngles& a, const CEulerAngles& b, float epsilon) {
  return __builtin_fabsf(a.GetRoll().AsRadians() - b.GetRoll().AsRadians()) < epsilon &&
         __builtin_fabsf(a.GetPitch().AsRadians() - b.GetPitch().AsRadians()) < epsilon &&
         __builtin_fabsf(a.GetYaw().AsRadians() - b.GetYaw().AsRadians()) < epsilon;
}

bool small_enough(const CEulerAngles& v, float epsilon) {
  return __builtin_fabsf(v.GetRoll().AsRadians()) < epsilon && __builtin_fabsf(v.GetPitch().AsRadians()) < epsilon &&
         __builtin_fabsf(v.GetYaw().AsRadians()) < epsilon;
}
