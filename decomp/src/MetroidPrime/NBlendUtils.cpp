#include "MetroidPrime/NBlendUtils.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"

#include "libm.h"

namespace NBlendUtils {

static const float skEpsilon = 0.00001f;
static const float skHalfPi = CMath::skPi * 0.5f;

static inline float Lerp(float a, float b, float t) { return a + (b - a) * t; }

static inline float AreaUnderSlope(float start, float end, float duration) {
  return start * duration + (end - start) * duration * 0.5f;
}

EInputChangeDirection GetInputChangeDirection(float change, float deadZone) {
  if (__builtin_fabsf(change) < deadZone) {
    return kICD_None;
  }
  return change < 0.f ? kICD_Decreasing : kICD_Increasing;
}

float LinearInterpolant(float a, float value, float b) {
  const float max = CMath::FastMax(a, b);
  const float min = CMath::FastMin(a, b);
  if (__builtin_fabsf(max - min) < skEpsilon) {
    return 1.f;
  }
  return (CMath::Clamp(min, value, max) - min) / (max - min);
}

float YawLinearInterpolant(CAbsAngle a, CAbsAngle value, CAbsAngle b) {
  const float start = a.AsDegrees();
  float current = value.AsDegrees();
  float end = b.AsDegrees();
  if (end < start) {
    end += 360.f;
  }
  if (current < start) {
    current += 360.f;
  }
  return LinearInterpolant(start, current, end);
}

CAbsAngle LerpYaw(CAbsAngle from, CAbsAngle to, float t) {
  t = CMath::Clamp(0.f, t, 1.f);
  float start = from.AsDegrees();
  const float end = to.AsDegrees();
  float change = end - start;
  if (change > 0.f) {
    if (!(change <= 180.f)) {
      start += 360.f;
      change = end - start;
    }
  } else if (!(change >= -180.f)) {
    change = end + 360.f - start;
  }
  return CAbsAngle::FromDegrees(start + change * t);
}

float SlowStartFastFinishFilter(float a, float value, float b) {
  return 1.f - CMath::FastSinR(skHalfPi - LinearInterpolant(a, value, b) * skHalfPi);
}

float FastStartSlowFinishFilter(float a, float value, float b) {
  return CMath::FastSinR(LinearInterpolant(a, value, b) * skHalfPi);
}

float SlowStartSlowFinishFilter(float a, float value, float b) {
  return CMath::FastSinR(LinearInterpolant(a, value, b) * CMath::skPi - skHalfPi) * 0.5f + 0.5f;
}

void CSingleAxisSmoothBlender::ResetToValue(float value) {
  mCurrentValue = mInitialValue = Remap(value);
  mWidenTime = 0.f;
  mDirection = kICD_None;
}

// The same direction as a number in the range, or else the one nearest to it.
float CSingleAxisSmoothBlender::RemapForCircle(float value) {
  if (value < mMin) {
    const float next = value + 360.f;
    if (next >= mMin && next <= mMax) {
      return next;
    }
    const float distance = mMin - value;
    const float nextDistance = next < mMin ? mMin - next : next - mMax;
    return distance < nextDistance ? value : next;
  }
  if (value > mMax) {
    const float previous = value - 360.f;
    if (previous >= mMin && previous <= mMax) {
      return previous;
    }
    const float distance = value - mMax;
    const float previousDistance = previous < mMin ? mMin - previous : previous - mMax;
    return distance < previousDistance ? value : previous;
  }
  return value;
}

inline float CSingleAxisSmoothBlender::GetExpansion(float distance) const {
  const float t = FastStartSlowFinishFilter(mNearDistance, distance, mFarDistance);
  return CMath::FastMin(distance, Lerp(mExpansionNear, mExpansionFar, t));
}

inline float CSingleAxisSmoothBlender::GetContraction(float distance, float dt) const {
  const float t = FastStartSlowFinishFilter(mNearDistance, distance, mFarDistance);
  return distance * dt / Lerp(mContractionTimeNear, mContractionTimeFar, t);
}

void CSingleAxisSmoothBlender::SetCurrentValue(float value) {
  value = Remap(value);
  const EInputChangeDirection direction = GetInputChangeDirection(value - mCurrentValue, mDeadZone);
  if (direction != mDirection) {
    mWidenTime = mWidenDuration;
  }
  mDirection = direction;
  if (value < mMin) {
    mMin -= GetExpansion(mMin - value);
  }
  if (value > mMax) {
    mMax += GetExpansion(value - mMax);
  }
  mCurrentValue = value;
}

float CSingleAxisSmoothBlender::Update(float dt) {
  if (mWidenTime > 0.f || __builtin_fabsf(mMax - mMin) < mFarDistance * 0.2f) {
    mMin -= mWidenStep;
    mMax += mWidenStep;
  }
  if (mMin < mCurrentValue) {
    mMin += GetContraction(mCurrentValue - mMin, dt);
    if (__builtin_fabsf(mMin - mCurrentValue) < skEpsilon) {
      mMin = mCurrentValue;
    }
  }
  if (mMax > mCurrentValue) {
    mMax -= GetContraction(mMax - mCurrentValue, dt);
    if (__builtin_fabsf(mMax - mCurrentValue) < skEpsilon) {
      mMax = mCurrentValue;
    }
  }
  if (mAxisType == kAT_Circular) {
    if (mMin < 0.f && mMax < 0.f && mCurrentValue < 0.f) {
      mMin += 360.f;
      mMax += 360.f;
      mCurrentValue += 360.f;
    }
    if (mMin > 360.f && mMax > 360.f && mCurrentValue > 360.f) {
      mMin -= 360.f;
      mMax -= 360.f;
      mCurrentValue -= 360.f;
    }
  }
  mWidenTime = CMath::FastMax(mWidenTime - dt, 0.f);
  return GetAverageValue();
}

float CSingleAxisSmoothBlender::GetAverageValue() const {
  const float average = (mMin + mMax) * 0.5f;
  return mAxisType == kAT_Circular ? fmodf(average, 360.f) : average;
}

void CSingleAxisSmoothBlender::Reset() {
  mMin = mMax = 0.f;
  mCurrentValue = 0.f;
}

void CSingleAxisSmoothBlender::ResetTo(float value) {
  mCurrentValue = fmodf(value, 360.f);
  mMin = mMax = mCurrentValue;
}

void CBinaryTimeHysteresisFilter::SetNextValue(bool value) {
  if (mNextValue != value) {
    mTime = 0.f;
  }
  mNextValue = value;
}

bool CBinaryTimeHysteresisFilter::GetCurrentValue() const { return mCurrentValue; }

bool CBinaryTimeHysteresisFilter::Update(float dt) {
  if (mCurrentValue != mNextValue) {
    mTime += dt;
    if (mTime >= mStableTime) {
      mCurrentValue = mNextValue;
      mTime = 0.f;
    }
  }
  return mCurrentValue;
}

void CBinaryTimeHysteresisFilter::ResetToValue(bool value) {
  mCurrentValue = value;
  mNextValue = value;
  mTime = 0.f;
}

float CBinaryTimeHysteresisFilter::GetStableTimeInterpolant() const {
  if (__builtin_fabsf(mStableTime) < skEpsilon) {
    return 1.f;
  }
  return CMath::Clamp(0.f, mTime, mStableTime) / mStableTime;
}

void CreateLinearSlopeSegmentsForFixedStartEndAndDuration(float start, float end, float duration, float integral,
                                                          rstl::vector< SLinearSlopeSegment >& segments) {
  // Half the time to one value, half the time from there.
  const float middle =
      (integral + integral) / duration - (CMath::FastMin(start, end) + CMath::FastMax(start, end)) * 0.5f;
  if (!(AreaUnderSlope(start, end, duration) > integral) || middle >= 0.f) {
    segments.reserve(2);
    segments.push_back({0.f, duration * 0.5f, start, middle});
    segments.push_back({duration * 0.5f, duration, middle, end});
    return;
  }

  // Two slopes with half the average between them.
  const float level = integral / duration * 0.5f;
  const float halfLevel = level * 0.5f;
  const float halfStart = start * 0.5f;
  const float halfEnd = end * 0.5f;
  const float time = (integral - halfLevel * duration - halfEnd * duration) / (halfStart - halfEnd);
  if (time >= 0.f && time <= duration) {
    segments.reserve(2);
    segments.push_back({0.f, time, start, level});
    segments.push_back({time, duration, level, end});
    return;
  }

  // Down to it, along it, and on to the end, with the time shared out by the two values.
  const float share = start / (start + end);
  const float startTime = share * duration;
  const float endTime = duration - startTime;
  const float startArea = startTime * halfLevel;
  const float endArea = endTime * halfLevel;
  const float levelStart = (share * integral - startArea - startArea) / (halfStart - halfLevel);
  const float levelEnd = startTime + (endTime - ((1.f - share) * integral - endArea - endArea) / (halfEnd - halfLevel));
  segments.reserve(4);
  segments.push_back({0.f, levelStart, start, level});
  segments.push_back({levelStart, startTime, level, level});
  segments.push_back({startTime, levelEnd, level, level});
  segments.push_back({levelEnd, duration, level, end});
}

float CalculateIntegralAtTime(const rstl::vector< SLinearSlopeSegment >& segments, float time) {
  float integral = 0.f;
  for (const SLinearSlopeSegment& segment : segments) {
    if (segment.mStartTime <= time) {
      const float t = LinearInterpolant(segment.mStartTime, time, segment.mEndTime);
      const float until = Lerp(segment.mStartTime, segment.mEndTime, t);
      const float value = Lerp(segment.mStartValue, segment.mEndValue, t);
      integral += AreaUnderSlope(segment.mStartValue, value, CMath::FastMax(0.f, until - segment.mStartTime));
    }
  }
  return integral;
}

STransformAngles STransformAngles::Delta(const STransformAngles& other) const {
  const CAbsAngle yaw = CAbsAngle::FromRadians(mYaw.AsRadians() - other.mYaw.AsRadians());
  return STransformAngles(CRelAngle::FromRadians(mPitch.AsRadians() - other.mPitch.AsRadians()),
                          CAbsAngle::FromRadians(yaw.AsRadians()),
                          CRelAngle::FromRadians(mRoll.AsRadians() - other.mRoll.AsRadians()));
}

STransformAngles& STransformAngles::operator*=(float scale) {
  float yaw = mYaw.AsDegrees();
  if (yaw > 180.f) {
    yaw = -(360.f - yaw);
  }
  mPitch = CRelAngle::FromRadians(mPitch.AsRadians() * scale);
  mYaw = CAbsAngle::FromDegrees(yaw * scale);
  mRoll = CRelAngle::FromRadians(mRoll.AsRadians() * scale);
  return *this;
}

STransformAngles STransformAngles::operator+(const STransformAngles& other) const {
  return STransformAngles(CRelAngle::FromRadians(mPitch.AsRadians() + other.mPitch.AsRadians()),
                          CAbsAngle::FromRadians(mYaw.AsRadians() + other.mYaw.AsRadians()),
                          CRelAngle::FromRadians(mRoll.AsRadians() + other.mRoll.AsRadians()));
}

static inline CRelAngle ClampToEitherSide(const CRelAngle& angle, const CRelAngle& max) {
  return CRelAngle::FromRadians(CMath::Clamp(-max.AsRadians(), angle.AsRadians(), max.AsRadians()));
}

void STransformAngles::Clamp(const CRelAngle& maxPitch, const CAbsAngle& maxYaw, const CRelAngle& maxRoll) {
  mPitch = ClampToEitherSide(mPitch, maxPitch);
  // Around a full turn, so that both sides of 0 are next to each other.
  float yaw = mYaw.AsDegrees();
  if (!(yaw > 180.f)) {
    yaw += 360.f;
  }
  yaw = CMath::Clamp(360.f - maxYaw.AsDegrees(), yaw, maxYaw.AsDegrees() + 360.f);
  mYaw = CAbsAngle::FromDegrees(yaw - 360.f);
  mRoll = ClampToEitherSide(mRoll, maxRoll);
}

CAbsAngle get_yaw_from_forward_direction(const CUnitVector3f& forward) {
  if (__builtin_fabsf(__builtin_fabsf(CVector3f::Dot(forward, CVector3f(0.f, 1.f, 0.f))) - 1.f) < skEpsilon) {
    return CAbsAngle::FromRadians(0.f);
  }
  const CVector3f flat = CVector3f(forward.GetX(), 0.f, forward.GetZ()).AsNormalizedOrZero();
  const CVector3f ahead(0.f, 0.f, 1.f);
  const float angle = float(acos(double(CMath::Clamp(-1.f, CVector3f::Dot(flat, ahead), 1.f))));
  const float yaw = CVector3f::Cross(ahead, flat).GetY() < 0.f ? -angle : angle;
  return CAbsAngle::FromRadians(CMath::Clamp(-CMath::skPi, yaw, CMath::skPi));
}

CVector3f get_flat_heading_from_yaw_angle(const CAbsAngle& yaw) {
  return CQuaternion::AxisAngle(CUnitVector3f(CVector3f::skUpVector), CRelAngle::FromRadians(yaw.AsRadians()))
      .Transform(CVector3f::skForwardVector);
}

static inline CRelAngle AngleFromSine(float sine) {
  const float angle = float(asin(double(CMath::Clamp(-1.f, sine, 1.f))));
  return CRelAngle::FromRadians(CMath::Clamp(-skHalfPi, angle, skHalfPi));
}

CRelAngle get_pitch_from_forward_direction(const CUnitVector3f& forward) { return AngleFromSine(-forward.GetY()); }

CRelAngle get_roll_from_left_direction(const CUnitVector3f& left) { return AngleFromSine(left.GetY()); }

STransformAngles extract_angles_from_transform(const CTransform4f& xf) {
  STransformAngles angles;
  angles.mYaw = get_yaw_from_forward_direction(CUnitVector3f(xf.GetColumn(2)));
  angles.mPitch = get_pitch_from_forward_direction(CUnitVector3f(xf.GetColumn(2)));
  angles.mRoll = get_roll_from_left_direction(CUnitVector3f(xf.GetColumn(0)));
  return angles;
}

CTransform4f compose_transform_from_angles(const STransformAngles& angles, const CVector3f& position) {
  const CQuaternion roll = CQuaternion::RollRotation(angles.mRoll);
  const CQuaternion pitch = CQuaternion::PitchRotation(angles.mPitch);
  const CQuaternion yaw = CQuaternion::YawRotation(CRelAngle::FromDegrees(angles.mYaw.AsDegrees()));
  const CQuaternion rotation = CQuaternion::Multiply(CQuaternion::Multiply(yaw, pitch), roll);
  const CVector3f forward = rotation.Transform(CVector3f::skForwardVector);
  const CVector3f left = rotation.Transform(CVector3f::skLeftVector);
  const CVector3f up = rotation.Transform(CVector3f::skUpVector);
  return CTransform4f::FromColumns(left, up, forward, position);
}

} // namespace NBlendUtils
