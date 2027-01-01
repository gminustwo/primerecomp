#pragma once

#include "Kyoto/Math/CAbsAngle.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/vector.hpp"

class CTransform4f;
class CUnitVector3f;

namespace NBlendUtils {

// Names of the values are guesses.
enum EInputChangeDirection { kICD_Decreasing, kICD_None, kICD_Increasing };

// How a value changes over a part of the time: from one value to another at an even rate.
struct SLinearSlopeSegment {
  float mStartTime;
  float mEndTime;
  float mStartValue;
  float mEndValue;
};
CHECK_SIZEOF(SLinearSlopeSegment, 0x10);

struct STransformAngles {
  CRelAngle mPitch;
  CAbsAngle mYaw;
  CRelAngle mRoll;

  inline STransformAngles()
  : mPitch(CRelAngle::FromRadians(0.f)), mYaw(CAbsAngle::FromRadians(0.f)), mRoll(CRelAngle::FromRadians(0.f)) {}
  inline STransformAngles(CRelAngle pitch, CAbsAngle yaw, CRelAngle roll) : mPitch(pitch), mYaw(yaw), mRoll(roll) {}
  // The game hands these over by address, so copying isn't trivial.
  inline STransformAngles(const STransformAngles& other)
  : mPitch(other.mPitch), mYaw(other.mYaw), mRoll(other.mRoll) {}

  STransformAngles Delta(const STransformAngles& other) const;
  STransformAngles& operator*=(float scale);
  STransformAngles operator+(const STransformAngles& other) const;
  // Each angle at most this far from 0, to either side.
  void Clamp(const CRelAngle& maxPitch, const CAbsAngle& maxYaw, const CRelAngle& maxRoll);
};
CHECK_SIZEOF(STransformAngles, 0xc);

// Follows a value with a range around it that grows as the value leaves it and closes in on it again; the middle of the
// range is the smooth value. All names of members are guesses.
class CSingleAxisSmoothBlender {
public:
  enum EAxisType { kAT_Linear, kAT_Circular }; // circular: degrees

  void ResetToValue(float value);
  float RemapForCircle(float value);
  void SetCurrentValue(float value);
  float Update(float dt);
  float GetAverageValue() const;
  void Reset();
  void ResetTo(float value);

private:
  inline float Remap(float value) { return mAxisType == kAT_Circular ? RemapForCircle(value) : value; }
  // How far a side of the range goes toward a value outside of it.
  float GetExpansion(float distance) const;
  float GetContraction(float distance, float dt) const;

  EInputChangeDirection mDirection;
  EAxisType mAxisType;
  float mCurrentValue;
  float mInitialValue;
  float mWidenTime;
  float mDeadZone;
  float mWidenStep;
  float mWidenDuration;
  float mMin;
  float mMax;
  float mExpansionNear;
  float mExpansionFar;
  float mNearDistance;
  float mFarDistance;
  float mContractionTimeNear;
  float mContractionTimeFar;
};
CHECK_SIZEOF(CSingleAxisSmoothBlender, 0x40);

// A switch that changes only after its input has been the other way for some time.
class CBinaryTimeHysteresisFilter {
public:
  void SetNextValue(bool value);
  bool GetCurrentValue() const;
  bool Update(float dt);
  void ResetToValue(bool value);
  float GetStableTimeInterpolant() const;

private:
  bool mCurrentValue;
  bool mNextValue;
  float mTime;
  float mStableTime;
};
CHECK_SIZEOF(CBinaryTimeHysteresisFilter, 0xc);

EInputChangeDirection GetInputChangeDirection(float change, float deadZone);

// Where a value is between two others, from 0 to 1.
float LinearInterpolant(float a, float value, float b);
float YawLinearInterpolant(CAbsAngle a, CAbsAngle value, CAbsAngle b);
CAbsAngle LerpYaw(CAbsAngle from, CAbsAngle to, float t);
float SlowStartFastFinishFilter(float a, float value, float b);
float FastStartSlowFinishFilter(float a, float value, float b);
float SlowStartSlowFinishFilter(float a, float value, float b);

// Goes from one value to another in the given time so that the integral over it is the given one.
void CreateLinearSlopeSegmentsForFixedStartEndAndDuration(float start, float end, float duration, float integral,
                                                          rstl::vector< SLinearSlopeSegment >& segments);
float CalculateIntegralAtTime(const rstl::vector< SLinearSlopeSegment >& segments, float time);

CAbsAngle get_yaw_from_forward_direction(const CUnitVector3f& forward);
CVector3f get_flat_heading_from_yaw_angle(const CAbsAngle& yaw);
CRelAngle get_pitch_from_forward_direction(const CUnitVector3f& forward);
CRelAngle get_roll_from_left_direction(const CUnitVector3f& left);
STransformAngles extract_angles_from_transform(const CTransform4f& xf);
CTransform4f compose_transform_from_angles(const STransformAngles& angles, const CVector3f& position);

} // namespace NBlendUtils
