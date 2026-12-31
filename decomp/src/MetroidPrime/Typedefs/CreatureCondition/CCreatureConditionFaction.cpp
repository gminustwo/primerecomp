#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionFaction.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NFaction.hpp"

CCreatureConditionFaction::CCreatureConditionFaction(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties), mFactions(GetData().mFactionFlags.mFactions) {}

CCreatureConditionFaction::~CCreatureConditionFaction() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionFaction, 0x9e6048f5)
TYPEDEF_CLASS_BUILDS(CreatureConditionFaction, CreatureCondition)

void CCreatureConditionFaction::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionFaction::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                       const CUseConditionTarget* target) const {
  return target && mFactions.AnyMatchingSetBits(NFaction::GetFactions(mgr.GetObjectManager(), *target->GetEntityGOC()));
}
