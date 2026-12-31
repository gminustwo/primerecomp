#include "MetroidPrime/Typedefs/OrientationSplineControl/CTargetOrientationSplineControl.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NTargetSplineControlUtils.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

CTargetOrientationSplineControl::CTargetOrientationSplineControl(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IOrientationSplineControl(properties)
, mTargetId(kInvalidUniqueId)
, mTargetPosition(CVector3f::skZeroVector)
, mConvergence(LdrToConvergence(GetData().mConvergence))
, mAxes(NActorUtils::build_orientation_axis_flags(GetData().mOrientationAxisFlags)) {}

CTargetOrientationSplineControl::~CTargetOrientationSplineControl() {}

TYPEDEF_CLASS_SOURCE(TargetOrientationSplineControl, 0x39c3a3cb)
TYPEDEF_CLASS_BUILDS(TargetOrientationSplineControl, OrientationSplineControl)

void CTargetOrientationSplineControl::Update(CStateManager& mgr, const ISplineMotionContext& context) {
  const TUniqueId oldTarget = mTargetId;
  mTargetId = NTargetSplineControlUtils::FindTarget(
      mgr, context, NTargetSplineControlUtils::ESplineTargetType(GetData().mSplineTargetType),
      NSplineMotionGOC::EAllowInactiveTargets(GetData().mAllowInactiveTargets));
  mTargetId = NTargetSplineControlUtils::FilterTargetsByThreshold(mgr, context, mTargetId, oldTarget,
                                                                  GetData().mTargetThreshold);
  const CEntityGOC* target = CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetId));
  if (target == nullptr) {
    return;
  }
  if (oldTarget == TUniqueId(uint(-1))) {
    mTargetPosition = context.GetCentroidOfMovedObjects(mgr);
  }
  const NTargetSplineControlUtils::EPredictPositionFlags flags =
      GetData().mPredictHorizontalOnly ? NTargetSplineControlUtils::kPPF_KeepHeight
      : GetData().mPredictTarget       ? NTargetSplineControlUtils::kPPF_Full
                                       : NTargetSplineControlUtils::kPPF_None;
  NTargetSplineControlUtils::ApplyConvergence(
      context, NTargetSplineControlUtils::PredictTargetPosition(mgr, target, flags, GetData().mPredictionTime),
      mTargetPosition, mConvergence);
}

void CTargetOrientationSplineControl::CalculateRotation(const CStateManager& mgr, const ISplineMotionContext& context,
                                                        const CTransform4f& initialXf, const CTransform4f& xf,
                                                        ERequestFinalRotation requestFinal,
                                                        CAxisAngle& rotation) const {
  const CEntityGOC* target = CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetId));
  if (target == nullptr) {
    return;
  }
  CVector3f forward = xf.GetColumn(2);
  CVector3f heading = CVector3f::skZeroVector;
  NTargetSplineControlUtils::AcquireHeading(target, xf, mTargetPosition, GetData().mTargetOffset,
                                            NTargetSplineControlUtils::EOffsetInLocalSpace(GetData().mLocalOffset),
                                            heading);
  if (GetData().mKeepLevel) { // stays level
    const CVector3f local = xf.GetRotation().GetInverse() * heading;
    heading = xf.GetRotation() * CVector3f(local.GetX(), 0.f, local.GetZ());
  }
  // With a single axis the heading can only be across it.
  if (mAxes == NActorUtils::kOAF_X) {
    const CVector3f axis = xf.GetColumn(0);
    heading = heading - axis * CVector3f::Dot(axis, heading);
  } else if (mAxes == NActorUtils::kOAF_Y) {
    const CVector3f axis = xf.GetColumn(1);
    heading = heading - axis * CVector3f::Dot(axis, heading);
  } else if (mAxes == NActorUtils::kOAF_Z) {
    const CVector3f axis = xf.GetColumn(2);
    heading = heading - axis * CVector3f::Dot(axis, heading);
  }
  if (!forward.IsNormalizable() || !heading.IsNormalizable()) {
    return;
  }
  forward.Normalize();
  heading.Normalize();
  CQuaternion turn;
  const float speed = GetData().mMaxTurnSpeed;
  if (requestFinal != kRFR_Yes && !(speed <= 0.f)) {
    turn = CQuaternion::SafeShortestRotationArcClamped(
        forward, heading, CRelAngle::FromRadians(speed * context.GetDeltaTime() * (CMath::skPi / 180.f)));
  } else {
    turn = CQuaternion::SafeShortestRotationArc(forward, heading);
  }
  CTransform4f result = turn.BuildTransform4f() * xf.GetRotation();
  if (mAxes == (NActorUtils::kOAF_X | NActorUtils::kOAF_Y)) { // upright again
    const CVector3f newForward = result.GetColumn(2);
    const CVector3f translation = result.GetColumn(3);
    const CVector3f left = CVector3f::Cross(CVector3f::skUpVector, newForward).AsNormalizedOrZero();
    const CVector3f up = CVector3f::Cross(newForward, left).AsNormalizedOrZero();
    result = CTransform4f::FromColumns(left, up, newForward, translation);
  }
  rotation = CAxisAngle::FromTransform4f(result);
}

float CTargetOrientationSplineControl::CalculateMaxTime(const CStateManager& mgr,
                                                        const ISplineMotionContext& context) const {
  return 0.f;
}

bool CTargetOrientationSplineControl::HasUserDefinedMaxTime() const { return false; }

bool CTargetOrientationSplineControl::SupportsRotationAsAngularVelocity() const { return false; }
