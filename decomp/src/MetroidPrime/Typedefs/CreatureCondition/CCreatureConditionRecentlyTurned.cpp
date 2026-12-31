#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionRecentlyTurned.hpp"

#include "Kyoto/Math/CRelAngle.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureTurnBehaviorGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"

CCreatureConditionRecentlyTurned::CCreatureConditionRecentlyTurned(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionRecentlyTurned::~CCreatureConditionRecentlyTurned() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionRecentlyTurned, 0xe6577b10)
TYPEDEF_CLASS_BUILDS(CreatureConditionRecentlyTurned, CreatureCondition)

void CCreatureConditionRecentlyTurned::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionRecentlyTurned::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                              const CUseConditionTarget* target) const {
  const CCreatureTurnBehaviorGOC* turning =
      FindComponent< CCreatureTurnBehaviorGOC >(mgr, evaluator.GetEntityGOC(), 0x8bb84eb1);
  if (!turning || !(turning->GetTimeSinceTurn() <= GetData().mMaxTime)) {
    return false;
  }
  const float angle = __builtin_fabsf(CRelAngle::FromRadians(turning->GetLastTurnAngle()).AsDegrees());
  return angle > GetData().mMinMaxDouble.mMin && angle <= GetData().mMinMaxDouble.mMax;
}
