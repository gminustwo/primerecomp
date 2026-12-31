#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionRecentlySelectedAction.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonActionData.hpp"
#include "MetroidPrime/Typedefs/CreatureAction/ICreatureAction.hpp"

CCreatureConditionRecentlySelectedAction::CCreatureConditionRecentlySelectedAction(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionRecentlySelectedAction::~CCreatureConditionRecentlySelectedAction() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionRecentlySelectedAction, 0x76756c68)
TYPEDEF_CLASS_BUILDS(CreatureConditionRecentlySelectedAction, CreatureCondition)

void CCreatureConditionRecentlySelectedAction::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionRecentlySelectedAction::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                      const CUseConditionTarget* target) const {
  const CCreatureDeployActionBehaviorGOC* actions =
      FindComponent< CCreatureDeployActionBehaviorGOC >(mgr, evaluator.GetEntityGOC(), 0x949e5bbe);
  if (!actions) {
    return false;
  }
  typedef rstl::reserved_circular_buffer< const ICreatureAction*, 6 > THistory;
  const THistory& history = actions->GetHistory();
  const int count = GetData().mMaxActionsAgo < history.size() ? GetData().mMaxActionsAgo : history.size();
  for (THistory::const_iterator it = history.begin(); it != history.begin() + count; ++it) {
    if (*it && (*it)->GetCommonActionData().mAction == GetData().mAction) {
      return true;
    }
  }
  return false;
}
