#include "MetroidPrime/Typedefs/PositionSplineControl/CTargetPositionSplineControl.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NTargetSplineControlUtils.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

CTargetPositionSplineControl::CTargetPositionSplineControl(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPositionSplineControl(properties)
, mTargetId(kInvalidUniqueId)
, mTargetPosition(CVector3f::skZeroVector)
, mConvergence(LdrToConvergence(GetData().mConvergence)) {}

CTargetPositionSplineControl::~CTargetPositionSplineControl() {}

TYPEDEF_CLASS_SOURCE(TargetPositionSplineControl, 0xdb08643d)
TYPEDEF_CLASS_BUILDS(TargetPositionSplineControl, PositionSplineControl)

void CTargetPositionSplineControl::Update(CStateManager& mgr, const ISplineMotionContext& context) {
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

CVector3f CTargetPositionSplineControl::CalculatePosition(const CStateManager& mgr, const ISplineMotionContext& context,
                                                          const CTransform4f& initialXf, const CTransform4f& xf,
                                                          ERequestFinalPosition requestFinal) const {
  const CEntityGOC* target = CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetId));
  if (target != nullptr) {
    CVector3f heading = CVector3f::skZeroVector;
    NTargetSplineControlUtils::AcquireHeading(target, xf, mTargetPosition, GetData().mTargetOffset,
                                              NTargetSplineControlUtils::EOffsetInLocalSpace(GetData().mLocalOffset),
                                              heading);
    if (GetData().mKeepHeight) { // keeps its height
      const CVector3f local = xf.GetRotation().GetInverse() * heading;
      heading = xf.GetRotation() * CVector3f(local.GetX(), 0.f, local.GetZ());
    }
    if (heading.IsNormalizable()) {
      const float speed = GetData().mMaxSpeed;
      if (requestFinal != kRFP_Yes && !(speed <= 0.f)) {
        const float step = speed * context.GetDeltaTime();
        const float distance = heading.NormalizeWithMagnitude();
        return xf.GetColumn(3) + heading * CMath::FastMin(distance, step);
      }
      return xf.GetColumn(3) + heading;
    }
  }
  return xf.GetColumn(3);
}

float CTargetPositionSplineControl::CalculateMaxTime(const CStateManager& mgr,
                                                     const ISplineMotionContext& context) const {
  return 0.f;
}

bool CTargetPositionSplineControl::HasUserDefinedMaxTime() const { return false; }
