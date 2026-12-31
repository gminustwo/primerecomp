#pragma once

#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "types.h"

class CMatrix3f;
class CMayaSpline;
class CMotionSpline;
class CTransform4f;

struct SLdrSetTimeWithOffsetPayload;

// Where a spline motion puts something. Times are in seconds, angles in degrees.
namespace NSplineMotionUtils {
// Whether a control spline goes from 0 to 1 along the path, or up to its length.
enum EControlSplineNormalized { kCSN_No, kCSN_Yes };

// The names are guesses.
struct SPathMatch {
  float mLength;
  CVector3f mPosition;
  CVector3f mTangent;
  bool mFound; // or else it's only near
};

// Walks along a path, from a length on, until it is level with a place; without a direction that is as the path goes there.
SPathMatch find_matching_position_and_tangent(const CMotionSpline& path, const CVector3f& position, float length,
                                              const CVector3f& direction);

// The time a message asks for: from the start, from the present time or from the end.
float ComputeTimeWithOffset(const SLdrSetTimeWithOffsetPayload& payload, float initialTime, float time, float duration);
CVector3f CalculatePositionConstantSpeedSplineControl(float speed, const CMotionSpline& path, float time);
CVector3f CalculatePositionMotionControl(const CMayaSpline& control, const CMotionSpline& path, float time,
                                         EControlSplineNormalized normalized);
CVector3f CalculateXYZPositionSplineControl(const CMatrix3f& space, const CVector3f& origin, const CMayaSpline& x,
                                            const CMayaSpline& y, const CMayaSpline& z, float time);
CAxisAngle CalculateEulerOrientation(const CMayaSpline& x, const CMayaSpline& y, const CMayaSpline& z,
                                     CEulerAngles::ERotationOrder order, float time);
CAxisAngle CalculateAdoptSplineOrientation(const CMayaSpline& control, const CMayaSpline& bank,
                                           const CMotionSpline& path, const CTransform4f& xf,
                                           const CTransform4f& initial, const CVector3f& worldUp, bool level,
                                           bool relative, bool usePathTime, float time, float& length);
// Splines without knots leave the scale as it is; it never gets under 0.01.
CVector3f CalculateScaleSplineControl(const CVector3f& scale, const CMayaSpline& x, const CMayaSpline& y,
                                      const CMayaSpline& z, float time);
CVector3f CalculateUnifiedScaleSplineControl(const CVector3f& scale, const CMayaSpline& control, float time);
// How an object is turned after a step. The parameters' names are guesses.
CMatrix3f ApplyObjectRotation(bool asAngularVelocity, bool localSpace, bool relativeToSpline, const CMatrix3f& initial,
                              const CMatrix3f& current, const CAxisAngle& rotation, float dt);
// How far something moves that turns around a pivot instead of its own origin.
CVector3f CalculateTranslationFromRotationPivotOffset(const CMatrix3f& rotation, const CVector3f& pivot);
CVector3f ApplyObjectScale(bool relative, const CVector3f& initial, const CVector3f& scale);
} // namespace NSplineMotionUtils
