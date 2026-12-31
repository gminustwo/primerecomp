#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionTimeInCombat.hpp"

#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/NCreatureCondition.hpp"

CCreatureConditionTimeInCombat::CCreatureConditionTimeInCombat(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties), mTime(GetData().mTime) {}

CCreatureConditionTimeInCombat::~CCreatureConditionTimeInCombat() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionTimeInCombat, 0xfa3e613d)
TYPEDEF_CLASS_BUILDS(CreatureConditionTimeInCombat, CreatureCondition)

void CCreatureConditionTimeInCombat::Initialize(CStateManager& mgr, CEntityGOC& entity) {
  if (GetData().mRandomTime && GetData().mTime < GetData().mMaxTime) {
    mTime = entity.GetArea()->Random().RangeF(GetData().mTime, GetData().mMaxTime);
  }
}

bool CCreatureConditionTimeInCombat::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                            const CUseConditionTarget* target) const {
  const CEntityGOC* entity =
      NCreatureCondition::GetParticipant(GetData().mCreatureCondition_Participant, evaluator, target);
  if (!entity) {
    return false;
  }
  const CCreatureTargetingGOC* targeting = FindComponent< CCreatureTargetingGOC >(mgr, *entity, 0x2095a979);
  return NCreatureCondition::Compare(GetData().mCreatureCondition_ComparisonType,
                                     targeting ? targeting->GetTimeInCombat() : 0.f, mTime);
}
