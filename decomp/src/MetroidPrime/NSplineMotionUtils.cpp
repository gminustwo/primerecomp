#include "MetroidPrime/NSplineMotionUtils.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CMotionSpline.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSetTimeWithOffsetPayload.hpp"
#include "libm.h"

CAxisAngle NSplineMotionUtils::CalculateEulerOrientation(const CMayaSpline& x, const CMayaSpline& y,
                                                         const CMayaSpline& z, CEulerAngles::ERotationOrder order,
                                                         float time) {
  const CRelAngle pitch = CRelAngle::FromRadians(x.EvaluateAt(time, nullptr) * (CMath::skPi / 180.f));
  const CRelAngle roll = CRelAngle::FromRadians(z.EvaluateAt(time, nullptr) * (CMath::skPi / 180.f));
  const CRelAngle yaw = CRelAngle::FromRadians(y.EvaluateAt(time, nullptr) * (CMath::skPi / 180.f));
  return CEulerAngles::ToAxisAngle(CEulerAngles::FromPitchRollYaw(pitch, roll, yaw, order));
}

CVector3f NSplineMotionUtils::CalculateScaleSplineControl(const CVector3f& scale, const CMayaSpline& x,
                                                          const CMayaSpline& y, const CMayaSpline& z, float time) {
  const float scaleX = x.GetKnots().empty() ? scale.GetX() : x.EvaluateAt(time, nullptr);
  const float scaleY = y.GetKnots().empty() ? scale.GetY() : y.EvaluateAt(time, nullptr);
  const float scaleZ = z.GetKnots().empty() ? scale.GetZ() : z.EvaluateAt(time, nullptr);
  return CVector3f(CMath::FastMax(0.01f, scaleX), CMath::FastMax(0.01f, scaleY), CMath::FastMax(0.01f, scaleZ));
}

CVector3f NSplineMotionUtils::CalculateUnifiedScaleSplineControl(const CVector3f& scale, const CMayaSpline& control,
                                                                 float time) {
  const CVector3f result =
      control.GetKnots().empty() ? scale : CVector3f::skOneVector * control.EvaluateAt(time, nullptr);
  return CVector3f(CMath::FastMax(0.01f, result.GetX()), CMath::FastMax(0.01f, result.GetY()),
                   CMath::FastMax(0.01f, result.GetZ()));
}

CVector3f NSplineMotionUtils::CalculatePositionMotionControl(const CMayaSpline& control, const CMotionSpline& path,
                                                             float time, EControlSplineNormalized normalized) {
  const float along = control.EvaluateAt(time, nullptr);
  const float length = along * path.GetLength();
  return path.GetInterpolatedSplinePointByLength(normalized == kCSN_Yes ? length : along);
}

CVector3f NSplineMotionUtils::CalculateXYZPositionSplineControl(const CMatrix3f& space, const CVector3f& origin,
                                                                const CMayaSpline& x, const CMayaSpline& y,
                                                                const CMayaSpline& z, float time) {
  const float offsetX = x.EvaluateAt(time, nullptr);
  const float offsetY = y.EvaluateAt(time, nullptr);
  const float offsetZ = z.EvaluateAt(time, nullptr);
  return origin + space * CVector3f(offsetX, offsetY, offsetZ);
}

CVector3f NSplineMotionUtils::CalculatePositionConstantSpeedSplineControl(float speed, const CMotionSpline& path,
                                                                          float time) {
  return path.GetInterpolatedSplinePointByLength(CMath::Clamp(0.f, speed * time, path.GetLength()));
}

NSplineMotionUtils::SPathMatch
NSplineMotionUtils::find_matching_position_and_tangent(const CMotionSpline& path, const CVector3f& position,
                                                       float length, const CVector3f& direction) {
  const CVector3f given = direction.AsNormalizedOrZero();
  const bool useTangent = given == CVector3f::skZeroVector;
  SPathMatch result;
  result.mLength = length;
  result.mPosition = position;
  result.mTangent = CVector3f::skForwardVector;
  result.mFound = false;
  for (int tries = 5; tries > 0 && !result.mFound; --tries) {
    path.GetPointAndTangentByLength(result.mLength, result.mPosition, result.mTangent);
    const float step =
        CVector3f::Dot(useTangent ? result.mTangent.AsNormalized() : given, position - result.mPosition);
    result.mLength += step;
    if (path.IsClosed() && path.GetLength() > 0.f) {
      result.mLength -= path.GetLength() * float(int(result.mLength * (1.f / path.GetLength())));
    }
    result.mFound = __builtin_fabsf(step) <= 0.01f;
  }
  result.mLength = CMath::Clamp(0.f, result.mLength, path.GetLength());
  return result;
}

CMatrix3f NSplineMotionUtils::ApplyObjectRotation(bool asAngularVelocity, bool localSpace, bool relativeToSpline,
                                                  const CMatrix3f& initial, const CMatrix3f& current,
                                                  const CAxisAngle& rotation, float dt) {
  if (__builtin_fabsf(dt) < 1.1920929e-07f && asAngularVelocity) {
    return current;
  }
  CMatrix3f result = CAxisAngle::ToMatrix3f(rotation);
  if (relativeToSpline) {
    result = result * initial;
  } else if (asAngularVelocity) {
    result = localSpace ? current * result : result * current;
  } else if (localSpace) {
    result = initial * result;
  }
  return result;
}

CVector3f NSplineMotionUtils::CalculateTranslationFromRotationPivotOffset(const CMatrix3f& rotation,
                                                                          const CVector3f& pivot) {
  return pivot + rotation * -pivot;
}

CVector3f NSplineMotionUtils::ApplyObjectScale(bool relative, const CVector3f& initial, const CVector3f& scale) {
  const CVector3f result = relative ? CVector3f(initial.GetX() * scale.GetX(), initial.GetY() * scale.GetY(),
                                                initial.GetZ() * scale.GetZ())
                                    : scale;
  return CVector3f(CMath::FastMax(0.01f, result.GetX()), CMath::FastMax(0.01f, result.GetY()),
                   CMath::FastMax(0.01f, result.GetZ()));
}

CAxisAngle NSplineMotionUtils::CalculateAdoptSplineOrientation(const CMayaSpline& control, const CMayaSpline& bank,
                                                               const CMotionSpline& path, const CTransform4f& xf,
                                                               const CTransform4f& initial, const CVector3f& worldUp,
                                                               bool level, bool relative, bool usePathTime, float time,
                                                               float& length) {
  CTransform4f result(xf.BuildMatrix3f(), CVector3f::skZeroVector);
  CVector3f forward;
  if (usePathTime) {
    const SPathMatch match =
        find_matching_position_and_tangent(path, xf.GetTranslation(), length, CVector3f::skZeroVector);
    length = match.mLength;
    forward = match.mTangent;
  } else {
    forward = path.GetTangentByLength(control.EvaluateAt(time, nullptr) * path.GetMaxTime());
  }
  CVector3f up = worldUp;
  if (!(__builtin_fabsf(up.MagSquared() - 1.f) < 1e-05f)) {
    if (up.IsNormalizable()) {
      up.Normalize();
    } else {
      up = CVector3f(0.f, 1.f, 0.f);
    }
  }
  if (level) {
    forward.SetY(0.f);
    if (forward.IsNormalizable()) {
      forward.Normalize();
      result.SetRight(-CVector3f::Cross(forward, up));
      result.SetUp(up);
      result.SetForward(forward);
    }
  } else if (forward.IsNormalizable()) {
    forward.Normalize();
    CVector3f left = CVector3f::Cross(forward, up);
    if (!left.IsNormalizable()) {
      left = CVector3f::Cross(forward, result.GetColumn(1));
      if (!left.IsNormalizable()) {
        CVector3f other = CVector3f::Cross(forward, result.GetColumn(0));
        if (other.IsNormalizable()) {
          other.Normalize();
        }
        left = CVector3f::Cross(forward, other);
      }
    }
    left.Normalize();
    result = CTransform4f::FromColumns(-left, CVector3f::Cross(left, forward), forward, result.GetTranslation());
  }
  if (bank.GetKnotCount() != 0) {
    result = result * CTransform4f::RotateAxisAngle(
                          CUnitVector3f(0.f, 0.f, 1.f),
                          CRelAngle::FromRadians(bank.EvaluateAt(time, nullptr) * (CMath::skPi / 180.f)));
  }
  if (relative) {
    result = result * initial;
  }
  return CAxisAngle::FromTransform4f(result);
}

float NSplineMotionUtils::ComputeTimeWithOffset(const SLdrSetTimeWithOffsetPayload& payload, float initialTime,
                                                float time, float duration) {
  float base = 0.f;
  switch (int(payload.mSetTimeWithOffsetBase)) {
  case 0:
    base = initialTime;
    break;
  case 2:
    base = duration;
    break;
  case 3:
    base = time;
    break;
  default:
    break;
  }
  if (duration <= 0.f) {
    return 0.f;
  }
  const float result = base + __builtin_bit_cast(float, payload.xc_);
  if (!payload.x10_) {
    return CMath::FastMin(CMath::FastMax(0.f, result), duration);
  }
  const float wrapped = fmodf(result, duration);
  return wrapped < 0.f ? wrapped + duration : wrapped;
}
