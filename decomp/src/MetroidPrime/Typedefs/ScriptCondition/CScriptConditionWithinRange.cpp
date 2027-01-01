#include "MetroidPrime/Typedefs/ScriptCondition/CScriptConditionWithinRange.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NProjectile.hpp"

CScriptConditionWithinRange::CScriptConditionWithinRange(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IScriptCondition(properties) {}

CScriptConditionWithinRange::~CScriptConditionWithinRange() {}

TYPEDEF_CLASS_SOURCE(ScriptConditionWithinRange, 0x174fcbb6)
TYPEDEF_CLASS_BUILDS(ScriptConditionWithinRange, ScriptCondition)

void CScriptConditionWithinRange::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CScriptConditionWithinRange::Passes(const CStateManager& mgr, const CEntityGOC& entity,
                                         const CEntityGOC* other) const {
  if (!other) {
    return false;
  }
  const CVector3f position = entity.Placement().mTranslation;
  const CVector3f target = GetData().mPredictPosition
                               ? NProjectile::PredictTargetPosition(mgr, *other, GetData().mPredictionTime)
                               : other->Placement().mTranslation;
  const CVector3f offset = target - position;
  const float flat = offset.GetX() * offset.GetX();
  const float distance =
      (GetData().mIgnoreHeight ? flat : flat + offset.GetY() * offset.GetY()) + offset.GetZ() * offset.GetZ();
  const float radius = NActorTargeting::GetEntityRadius(mgr, *other);
  const float most = radius + GetData().mMaxDistance;
  if (distance > most * most) {
    return false;
  }
  const float least = GetData().mMinDistance;
  return !(least > 0.f && distance < (radius + least) * (radius + least));
}
