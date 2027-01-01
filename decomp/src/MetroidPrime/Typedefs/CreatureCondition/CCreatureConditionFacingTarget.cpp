#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionFacingTarget.hpp"

#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureAimingGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/NCreatureCondition.hpp"
#include "libm.h"

CCreatureConditionFacingTarget::CCreatureConditionFacingTarget(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionFacingTarget::~CCreatureConditionFacingTarget() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionFacingTarget, 0x31eef58a)
TYPEDEF_CLASS_BUILDS(CreatureConditionFacingTarget, CreatureCondition)

void CCreatureConditionFacingTarget::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionFacingTarget::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                            const CUseConditionTarget* target) const {
  if (!target) {
    return false;
  }
  CTransform4f from;
  CVector3f to;
  switch (int(GetData().mCreatureCondition_Direction)) {
  case NCreatureCondition::kD_SelfToTarget:
    from = evaluator.GetTransform();
    to = target->GetTransform().GetTranslation();
    break;
  case NCreatureCondition::kD_AimToTarget:
    from = evaluator.GetAimingTransform(mgr);
    to = target->GetTransform().GetTranslation();
    if (const CCreatureAimingGOC* aiming =
            FindComponent< CCreatureAimingGOC >(mgr, evaluator.GetEntityGOC(), 0x87cf06df)) {
      to = aiming->GetAimTargetPosition(mgr, *target->GetEntityGOC());
    }
    break;
  case NCreatureCondition::kD_TargetToSelf:
    from = target->GetTransform();
    to = evaluator.GetTransform().GetTranslation();
    break;
  default:
    return false;
  }
  const CVector3f forward = from.GetColumn(2);
  if (GetData().mPredictPlayer && target->GetEntityGOC()->IsPlayer()) {
    to = NPlayerUtils::PredictPlayerPosition(mgr, *target->GetEntityGOC(), GetData().mPredictionTime);
  }
  const CVector3f up = from.GetColumn(1);
  const CVector3f offset = to - from.GetTranslation();
  const float height = CVector3f::Dot(up, offset);
  const CVector3f level = offset - up * height;
  if (GetData().mUseMaxAngle) {
    if (!CVector3f::IsAngleBetweenLessThan(level, forward, CRelAngle::FromDegrees(GetData().mMaxAngle))) {
      return false;
    }
  } else {
    const float side = CVector3f::Dot(from.GetColumn(0), level);
    float angle = CVector3f::GetAngleDiff(level, forward);
    angle = side >= 0.f ? angle : -angle;
    if (angle < CRelAngle::FromDegrees(GetData().mMinMaxDouble.mMin).AsRadians() ||
        angle > CRelAngle::FromDegrees(GetData().mMinMaxDouble.mMax).AsRadians()) {
      return false;
    }
  }
  if (GetData().mCheckElevation) {
    const float elevation = atan2(height, level.Magnitude());
    if (elevation < CRelAngle::FromDegrees(GetData().mMinElevation).AsRadians() ||
        elevation > CRelAngle::FromDegrees(GetData().mMaxElevation).AsRadians()) {
      return false;
    }
  }
  return true;
}
